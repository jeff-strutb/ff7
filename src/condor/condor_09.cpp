#include "game.h"

/* @draft 0x00604940 ff7 func_00604940 */
void func_00604940(void)
{
    s16 local_8a;
    S_006049B9_8 *local_4i;

    local_4i = (S_006049B9_8 *)&D_00C529E0[0].f00;
    for (local_8a = 0; local_8a < 8; local_8a++) {
        if (local_4i->f08 != 255) {
            if (local_4i->f0C == 7) {
                func_00605170(local_4i, local_8a);
            } else {
                func_006049B9(local_4i, local_8a);
            }
        }
        local_4i++;
    }
}

/* @draft 0x006049B9 ff7 func_006049B9 */
void func_006049B9(S_006049B9_8 *arg0, int arg1)
{
    S_007711EE_mC *local_CCe;
    s16 local_C8b[2];
    s16 local_C4p[2];
    s16 local_C0p[2];
    s16 local_BCd[2];
    s16 local_B8n[2];
    s16 local_B4o[2];
    s16 local_B0o[2];
    s16 local_ACo[2];
    s16 local_A8m[2];
    s16 local_A4m[2];
    s16 local_A0j[2];
    s16 local_9Cd[2];
    s16 local_98n[2];
    s16 local_94n[2];
    s16 local_90o[2];
    s16 local_8Co[2];
    s16 local_88m[2];
    s16 local_84m[2];
    s16 local_80k;
    int local_7Co[30];
    S_00607093_8 *local_4i;

    local_C8b[0] = 4;
    local_C8b[1] = 1;
    local_C4p[0] = 0;
    local_C4p[1] = 1;
    local_C0p[0] = 1;
    local_C0p[1] = 0;
    local_BCd[0] = 0;
    local_BCd[1] = 1;
    local_B8n[0] = 0;
    local_B8n[1] = 0;
    local_B4o[0] = 2;
    local_B4o[1] = 1;
    local_B0o[0] = 0;
    local_B0o[1] = 2;
    local_ACo[0] = 2;
    local_ACo[1] = 0;
    local_A8m[0] = 2;
    local_A8m[1] = 3;
    local_A4m[0] = 0;
    local_A4m[1] = 4;
    local_A0j[0] = 4;
    local_A0j[1] = 0;
    local_9Cd[0] = 6;
    local_9Cd[1] = 5;
    local_98n[0] = 0;
    local_98n[1] = 6;
    local_94n[0] = 6;
    local_94n[1] = 1;
    local_90o[0] = 6;
    local_90o[1] = 7;
    local_8Co[0] = 4;
    local_8Co[1] = 6;
    local_88m[0] = 7;
    local_88m[1] = 4;
    local_84m[0] = 1;
    local_84m[1] = 7;
    if (arg0->f08 >= 64) {
        arg0->f08 = 255;
        arg0->f09 = 0;
    } else if (arg0->f08 <= 10) {
        D_00CB09F8[arg1].f08 = 0;
        if (!arg0->f09) {
            arg0->f08++;
            arg0->f09 = local_C8b[arg0->f08 * 3 + 1] - 1;
            arg0->f0A = local_C4p[arg0->f08 * 3];
            D_00CB09F8[arg1].f0C = 832;
            D_00CB09F8[arg1].f10 = 241;
            D_00CB09F8[arg1].f08 = 0;
        } else {
            arg0->f09--;
        }
        local_80k = local_C8b[arg0->f08 * 3];
        if (!local_80k) {
            D_00CB09F8[arg1].f3C = 0;
        }
        D_00CB09F8[arg1].f38 = 0;
        if (local_80k == 1) {
            D_00CB09F8[arg1].f3C = 1;
            D_00CB09F8[arg1].f30 = 0;
            D_00CB09F8[arg1].f34 = 1;
            D_00CB09F8[arg1].f38 = 9;
        }
        if (local_80k == 4) {
            D_00CB09F8[arg1].f3C = 1;
            D_00CB09F8[arg1].f30 = 0;
            D_00CB09F8[arg1].f34 = 3;
            D_00CB09F8[arg1].f38 = 10;
        }
        D_00CB09F8[arg1].f00 = (arg0->f0A & 3) * 64;
        D_00CB09F8[arg1].f02 = (arg0->f0A & 4) * 8;
        D_00CB09F8[arg1].f18 = arg0->f00 + 384 - D_00C52A7C - 160;
        D_00CB09F8[arg1].f1C = arg0->f02 + 616 - D_00C52A88 - 104;
        D_00CB09F8[arg1].f04 = 64;
        D_00CB09F8[arg1].f06 = 32;
        local_CCe = func_006719FA(D_00C51FFC + D_00CB09F8[arg1].f18 * D_00C51FF8, D_00C52000 + D_00CB09F8[arg1].f1C * D_00C51FF8 + D_00C52004, D_00CB09F8[arg1].f04 * D_00C51FF8, D_00CB09F8[arg1].f06 * D_00C51FF8, D_00CB09F8[arg1].f00, D_00CB09F8[arg1].f02, D_00CB09F8[arg1].f04, D_00CB09F8[arg1].f06, D_00CB09F8[arg1].f08, 0x3e4ccccd, 0x3f000000, (S_00428FFC_mC *)D_00C51C00[D_00CB09F8[arg1].f38].f00);
        D_00C51C00[D_00CB09F8[arg1].f38].f04 = 1;
    } else {
        arg0->f08++;
    }
    if (arg0->f08 == 12) {
        local_4i = (S_00607093_8 *)(int)local_7Co;
        local_4i->f48 = arg0->f00 + 256;
        local_4i->f4A = arg0->f02 + 528;
        local_4i->f4C = arg0->f04;
        local_4i->f22 = 64;
        local_4i->f23 = 32;
        local_4i->f12 = arg0->f0B;
        local_4i->f43 = arg0->f0C;
        func_00604ED7(local_4i);
    }
}

/* @draft 0x00604ED7 ff7 func_00604ED7 */
s16 func_00604ED7(S_00607093_8 *arg0)
{
    s16 local_8a;
    S_00607093_8 *local_4i;

    local_8a = func_00602B01(arg0, 20, 40);
    if (D_00CAE348) {
        for (local_8a = 0; local_8a < D_00CAE348; local_8a++) {
            local_4i = (S_00607093_8 *)D_00C52030[local_8a].f00;
            switch (arg0->f2B) {
            case 4:
            case 5:
                local_4i->f00 = local_4i->f00 | 0x10;
                if (!local_4i->f1C) {
                    local_4i->f1C = 40;
                }
                local_4i->f18 = 0;
                local_4i->f2E = func_006018D0(arg0, local_4i);
                func_00605011(local_4i);
                return 1;
            }
            if (!(local_4i->f00 & 0x10) && !local_4i->f1C) {
                local_4i->f00 = local_4i->f00 | 0x10;
                local_4i->f1C = 40;
                local_4i->f18 = 0;
                local_4i->f2E = func_006018D0(arg0, local_4i);
                func_00605011(local_4i);
            }
        }
    }
    return 0;
}

/* @draft 0x00605011 ff7 func_00605011 */
void func_00605011(S_00607093_8 *arg0)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_Cb = arg0->f2E;
    if (arg0->f2A != 2 || arg0->f2A != 3) {
        arg0->f2A = 3;
        local_4i = func_00606DDB(arg0);
    }
    local_4i = func_00607A75();
    if (local_4i != 255) {
        D_00C53350[local_4i].f00 = 1;
        D_00C53350[local_4i].f02 = local_Cb;
        D_00C53350[local_4i].f04 = arg0->f48;
        D_00C53350[local_4i].f06 = arg0->f4A;
        func_00607AB2(local_4i, local_Cb);
    }
    local_8 = arg0->f10;
    local_8 -= local_Cb;
    if (local_8 < 0) {
        local_8 = 0;
    }
    arg0->f10 = local_8;
    if (D_00C5202C != -1) {
        func_0060983D();
    }
    if (!local_8) {
        if (!arg0->f05) {
            arg0->f05 = 255;
            if (arg0->f06 < 16) {
                D_00C52180--;
            } else {
                D_00CADE54--;
            }
            func_0060916C();
        }
    } else {
        func_005FB4B4(225, 3, arg0->f48);
    }
}

/* @draft 0x00605170 ff7 func_00605170 */
void func_00605170(S_006049B9_8 *arg0, int arg1)
{
    S_007711EE_mC *local_CCe;
    s16 local_C8b[2];
    s16 local_C4p[2];
    s16 local_C0p[2];
    s16 local_BCd[2];
    s16 local_B8n[2];
    s16 local_B4o[2];
    s16 local_B0o[2];
    s16 local_ACo[2];
    s16 local_A8m[2];
    s16 local_A4m[2];
    s16 local_A0j[2];
    s16 local_9Cd[2];
    s16 local_98n[2];
    s16 local_94n[2];
    s16 local_90o[2];
    s16 local_8Co[2];
    s16 local_88m[2];
    s16 local_84m[2];
    s16 local_80k;
    int local_7Co[30];
    S_00607093_8 *local_4i;

    local_C8b[0] = 4;
    local_C8b[1] = 1;
    local_C4p[0] = 0;
    local_C4p[1] = 0;
    local_C0p[0] = 1;
    local_C0p[1] = 0;
    local_BCd[0] = 0;
    local_BCd[1] = 1;
    local_B8n[0] = 0;
    local_B8n[1] = 0;
    local_B4o[0] = 2;
    local_B4o[1] = 1;
    local_B0o[0] = 4;
    local_B0o[1] = 2;
    local_ACo[0] = 2;
    local_ACo[1] = 4;
    local_A8m[0] = 2;
    local_A8m[1] = 3;
    local_A4m[0] = 4;
    local_A4m[1] = 4;
    local_A0j[0] = 4;
    local_A0j[1] = 4;
    local_9Cd[0] = 6;
    local_9Cd[1] = 5;
    local_98n[0] = 4;
    local_98n[1] = 6;
    local_94n[0] = 6;
    local_94n[1] = 4;
    local_90o[0] = 3;
    local_90o[1] = 7;
    local_8Co[0] = 4;
    local_8Co[1] = 2;
    local_88m[0] = 7;
    local_88m[1] = 4;
    local_84m[0] = 1;
    local_84m[1] = 7;
    if (arg0->f08 >= 64) {
        arg0->f08 = 255;
        arg0->f09 = 0;
    } else if (arg0->f08 <= 10) {
        if (!arg0->f09) {
            arg0->f08++;
            arg0->f09 = local_C8b[arg0->f08 * 3 + 1] - 1;
            arg0->f0A = local_C4p[arg0->f08 * 3];
            D_00CB09F8[arg1].f0C = 832;
            D_00CB09F8[arg1].f10 = 241;
            D_00CB09F8[arg1].f08 = 0;
        } else {
            arg0->f09--;
        }
        local_80k = local_C8b[arg0->f08 * 3];
        if (!local_80k) {
            D_00CB09F8[arg1].f3C = 0;
        }
        D_00CB09F8[arg1].f38 = 0;
        if (local_80k == 1) {
            D_00CB09F8[arg1].f3C = 1;
            D_00CB09F8[arg1].f30 = 0;
            D_00CB09F8[arg1].f34 = 1;
            D_00CB09F8[arg1].f38 = 9;
        }
        if (local_80k == 4) {
            D_00CB09F8[arg1].f3C = 1;
            D_00CB09F8[arg1].f30 = 0;
            D_00CB09F8[arg1].f34 = 3;
            D_00CB09F8[arg1].f38 = 10;
        }
        D_00CB09F8[arg1].f00 = (arg0->f0A & 3) * 64;
        D_00CB09F8[arg1].f02 = (arg0->f0A & 4) * 8 + 64;
        D_00CB09F8[arg1].f18 = arg0->f00 + 384 - D_00C52A7C - 160;
        D_00CB09F8[arg1].f1C = arg0->f02 + 616 - D_00C52A88 - 110;
        D_00CB09F8[arg1].f04 = 64;
        D_00CB09F8[arg1].f06 = 32;
        local_CCe = func_006719FA(D_00CB09F8[arg1].f18 * D_00C51FF8 + D_00C51FFC, D_00CB09F8[arg1].f1C * D_00C51FF8 + D_00C52000 + D_00C52004, D_00CB09F8[arg1].f04 * D_00C51FF8, D_00CB09F8[arg1].f06 * D_00C51FF8, D_00CB09F8[arg1].f00, D_00CB09F8[arg1].f02, D_00CB09F8[arg1].f04, D_00CB09F8[arg1].f06, D_00CB09F8[arg1].f08, 0x3e4ccccd, 0x3f000000, (S_00428FFC_mC *)D_00C51C00[D_00CB09F8[arg1].f38].f00);
        if (D_00CB09F8[arg1].f34 == 3) {
            for (local_80k = 0; local_80k < 4; local_80k++) {
                *(u8 *)((char *)local_CCe + local_80k * 4 + 94) = 32;
                *(u8 *)((char *)local_CCe + local_80k * 4 + 93) = 32;
                *(u8 *)((char *)local_CCe + local_80k * 4 + 92) = 32;
                *(u8 *)((char *)local_CCe + local_80k * 4 + 95) = 255;
            }
        }
        D_00C51C00[D_00CB09F8[arg1].f38].f04 = 1;
    } else {
        arg0->f08++;
    }
    if (arg0->f08 == 10) {
        local_4i = (S_00607093_8 *)(int)local_7Co;
        local_4i->f48 = arg0->f00 + 256;
        local_4i->f4A = arg0->f02 + 528;
        local_4i->f4C = arg0->f04;
        local_4i->f22 = 32;
        local_4i->f23 = 32;
        local_4i->f12 = arg0->f0B;
        local_4i->f43 = arg0->f0C;
        func_00604ED7(local_4i);
    }
}

/* @draft 0x006056E9 ff7 func_006056E9 */
void func_006056E9(void)
{
    s16 local_8a;
    S_00607093_8 *local_4i;

    if (D_00C66300 <= 1 && (!D_00CAE354 && D_00C53C90 != 7)) {
        local_4i = (S_00607093_8 *)D_00CAF648;
        for (local_8a = 40; local_8a < 70; local_8a++) {
            if (local_4i->f00) {
                local_4i->f18--;
                if (!local_4i->f18) {
                    local_4i->f18 = local_4i->f1A;
                    if (local_4i->f06 == 24) {
                        func_006057AF(local_4i);
                    } else {
                        func_00605BC1(local_4i);
                    }
                }
            }
            *(int *)&local_4i += 120;
        }
    }
}

/* @draft 0x006057AF ff7 func_006057AF */
void func_006057AF(S_00607093_8 *arg0)
{
    s16 local_8a;
    s16 local_4i;

    func_005FFB46(arg0);
    switch (arg0->f2B) {
    case 0:
    case 1:
        arg0->f60 += 128;
        func_00604ED7(arg0);
        break;
    case 2:
    case 3:
        arg0->f60 += 512;
        local_4i = arg0->f0E >> 8;
        arg0->f52 += local_4i;
        arg0->f0E += 20;
        break;
    case 4:
    case 5:
        func_005FFB46(arg0);
        func_005FFB46(arg0);
        arg0->f60 = 512;
        if (arg0->f10 > 3) {
            if (arg0->f43 == 4) {
                local_4i = func_00604ED7(arg0);
            } else {
                local_4i = func_00605A11(arg0);
            }
            if (local_4i) {
                arg0->f10 = 2;
            }
        }
        arg0->f10--;
        if (!arg0->f10) {
            arg0->f00 = 0;
        }
    }
    switch (arg0->f2B) {
    case 0:
    case 1:
        arg0->f10--;
        if (!arg0->f10) {
            arg0->f00 = 0;
            arg0->f05 = 0;
            func_005FB3C6(0, 2);
        }
        break;
    case 2:
    case 3:
        local_8a = 0;
        if (arg0->f28 < arg0->f52 + 512) {
            local_8a++;
        } else {
            if (arg0->f26 == arg0->f48) {
                arg0->f58 = 0;
            }
            if (arg0->f28 == arg0->f4A) {
                arg0->f5A = 0;
            }
            if (!(arg0->f58 | arg0->f5A)) {
                local_8a++;
            }
        }
        if (local_8a) {
            arg0->f00 = 0;
            arg0->f05 = 0;
            local_4i = func_00605ADE(arg0);
        }
    }
}

/* @draft 0x00605A11 ff7 func_00605A11 */
s16 func_00605A11(S_00607093_8 *arg0)
{
    s16 local_8a;
    S_00607093_8 *local_4i;

    local_8a = func_00602B01(arg0, 0, 20);
    if (D_00CAE348) {
        for (local_8a = 0; local_8a < D_00CAE348; local_8a++) {
            local_4i = (S_00607093_8 *)D_00C52030[local_8a].f00;
            if (!(local_4i->f00 & 0x10)) {
                local_4i->f00 = local_4i->f00 | 0x10;
                if (!local_4i->f1C) {
                    local_4i->f1C = 40;
                }
                local_4i->f18 = 0;
                local_4i->f2E = func_006018D0(arg0, local_4i);
                func_00605011(local_4i);
                return 1;
            }
        }
    }
    return 0;
}

/* @draft 0x00605ADE ff7 func_00605ADE */
s16 func_00605ADE(S_00607093_8 *arg0)
{
    s16 local_8a;
    S_00605ADE_m4 *local_4i;

    local_4i = (S_00605ADE_m4 *)&D_00C529E0[0].f00;
    for (local_8a = 0; local_8a < 8; local_8a++) {
        if (local_4i->f08 == 255) {
            func_005FB4B4(15, 2, arg0->f48);
            D_00C529E0[local_8a].f08 = 0;
            D_00C529E0[local_8a].f00 = arg0->f50;
            D_00C529E0[local_8a].f02 = arg0->f52;
            D_00C529E0[local_8a].f04 = arg0->f54;
            D_00C529E0[local_8a].f0B = arg0->f12;
            D_00C529E0[local_8a].f0C = arg0->f43;
            return 1;
        }
        *(int *)&local_4i += 16;
    }
    return 0;
}

/* @draft 0x00605BC1 ff7 func_00605BC1 */
void func_00605BC1(S_00607093_8 *arg0)
{
    S_00605BC1_mC *local_Cb;
    s16 local_8;
    S_00605BC1_m4 *local_4i;

    if (arg0->f2A == 7) {
        local_Cb = (S_00605BC1_mC *)(arg0->f43 * 120 + (int)&D_00CAE388[0].f00);
        if (local_Cb->f05) {
            arg0->f00 = 0;
        }
        if (local_Cb->f2A != 2) {
            arg0->f00 = 0;
        }
    }
    if (arg0->f06 == 11) {
        local_8 = func_00602B01(arg0, 20, 40);
        if (local_8 != -1) {
            arg0->f00 = 0;
            arg0->f05 = 0;
            local_8 = func_00605ADE(arg0);
            local_4i = (S_00605BC1_m4 *)(arg0->f41 * 120 + (int)&D_00CAE388[0].f00);
            if (local_4i->f00 && local_4i->f06 == 13) {
                local_4i->f24 = local_4i->f24 & 0x7f;
            }
        }
    }
    func_005FF905(arg0);
    if (arg0->f2C == 255) {
        arg0->f00 = 0;
        arg0->f05 = 0;
    }
}

/* @draft 0x00605CC9 ff7 func_00605CC9 */
void func_00605CC9(s16 arg0, s16 arg1)
{
    int local_8a;
    int local_4i;

    local_8a = func_00661FF8(arg0 & 0x3ff) * arg1 >> 12;
    local_4i = func_00661FBD(arg0 & 0x3ff) * arg1 >> 12;
    switch (arg0 & 0xc00) {
    case 0:
        D_00C6697C = -local_8a;
        D_00C66980 = local_4i;
        break;
    case 0x400:
        D_00C6697C = -local_4i;
        D_00C66980 = -local_8a;
        break;
    case 0x800:
        D_00C6697C = local_8a;
        D_00C66980 = -local_4i;
        break;
    case 0xc00:
        D_00C6697C = local_4i;
        D_00C66980 = local_8a;
        break;
    default:
        D_00C6697C = local_8a;
        D_00C66980 = local_4i;
    }
}

/* @draft 0x00605DB3 ff7 func_00605DB3 */
u16 func_00605DB3(S_00605DB3_8 *arg0, s16 arg1)
{
    s16 local_1Ck[4];
    s16 local_14g;
    u16 local_10e;
    s16 local_Cg;
    s16 local_8g;
    S_00607093_8 *local_4i;

    local_10e = func_00607487(40, 69);
    if (local_10e != 0xffff) {
        if (arg1 <= 1) {
            local_8g = 24;
        } else {
            local_8g = arg1;
        }
        local_4i = (S_00607093_8 *)(local_10e * 120 + (int)&D_00CAE388[0].f00);
        D_00CADD48->f00 = local_8g;
        D_00CADD48->f04 = 0;
        D_00CADD48->f03 = 0;
        D_00CADD48->f02 = 0;
        D_00CADD48->f01 = 0;
        local_1Ck[0] = D_00CADD48->f01;
        local_1Ck[1] = D_00CADD48->f02;
        func_00607093(local_4i, D_00CADD48, local_10e, (S_00607093_14 *)(int)local_1Ck);
        local_4i->f48 = arg0->f48;
        local_4i->f4A = arg0->f4A;
        local_4i->f4C = arg0->f4C;
        local_4i->f50 = arg0->f50;
        local_4i->f52 = arg0->f52;
        local_4i->f54 = arg0->f54;
        local_4i->f34 = arg0->f34;
        local_4i->f4C -= 20;
        local_4i->f54 -= 20;
        local_4i->f12 = arg0->f12;
        local_4i->f18 = 1;
        local_4i->f1A = 1;
        local_4i->f43 = arg0->f06;
        if (arg1 <= 24) {
            if (arg1 <= 1) {
                local_4i->f2B = arg1;
                local_4i->f10 = arg0->f10;
                local_4i->f43 = arg0->f43;
            } else {
                local_4i->f10 = arg0->f14;
            }
            func_0060610D((S_0060610D_8 *)arg0, (S_00605DB3_8 *)local_4i);
            func_00606CAC(local_4i);
        }
        local_4i->f11 = local_4i->f10;
        switch (local_4i->f2B) {
        case 2:
        case 3:
            func_00605CC9(local_4i->f34, arg0->f14);
            break;
        default:
            func_00605CC9(local_4i->f34, 100);
        }
        local_4i->f26 = local_4i->f48 + D_00C6697C;
        local_4i->f28 = local_4i->f4A + D_00C66980;
        func_005FC49B(local_4i->f48, local_4i->f4A, local_4i->f26, local_4i->f28);
        local_4i->f58 = D_00C6697C;
        local_4i->f5A = D_00C66980;
        switch (local_4i->f2B) {
        case 2:
        case 3:
            if (local_4i->f58 == 256) {
                local_14g = local_4i->f48 - local_4i->f26;
            } else {
                local_14g = local_4i->f4A - local_4i->f28;
            }
            if (local_14g < 0) {
                local_14g = -local_14g;
            }
            local_Cg = 0;
            for (local_8g = 0; local_8g < local_14g / 2; local_8g++) {
                local_Cg += 20;
            }
            local_4i->f0E = -local_Cg + local_14g * 2;
        }
        return local_10e;
    }
    return 0xffff;
}

/* @draft 0x0060610D ff7 func_0060610D */
void func_0060610D(S_0060610D_8 *arg0, S_00605DB3_8 *arg1)
{
    switch (arg0->f06) {
    case 4:
    case 19:
        arg1->f2B = 4;
        arg1->f4A -= 16;
        arg1->f52 -= 16;
        arg1->f23 = 2;
        arg1->f22 = 2;
        func_005FB4B4(228, 3, arg1->f48);
        break;
    case 5:
        arg1->f2B = 0;
        func_005FB44C(243, 2, arg1->f48);
        break;
    case 6:
        arg1->f2B = 0;
        func_00605DB3(arg1, 0);
        func_00605DB3(arg1, 1);
        func_005FB44C(230, 2, arg1->f48);
        break;
    case 7:
        arg1->f2B = 2;
        arg1->f4A -= 40;
        arg1->f52 -= 40;
        func_005FB44C(231, 2, arg1->f48);
        break;
    case 8:
        arg1->f2B = 3;
        arg1->f4A -= 40;
        arg1->f52 -= 40;
        func_005FB44C(231, 2, arg1->f48);
        break;
    case 24:
        if (!arg1->f2B) {
            arg1->f48 -= 16;
            arg1->f50 -= 16;
        } else {
            arg1->f48 += 16;
            arg1->f50 += 16;
        }
        arg1->f2B = 0;
    }
}

/* @draft 0x0060631A ff7 func_0060631A */
void func_0060631A(void)
{
    S_0060631A_m4 *local_4i;

    local_4i = (S_0060631A_m4 *)D_00CB03E0;
    local_4i->f50 = 0x400;
    local_4i->f48 = 0x400;
    local_4i->f60 = 0;
    local_4i->f62 = 0;
    local_4i->f64 = 0;
    local_4i = (S_0060631A_m4 *)D_00CB0368;
    local_4i->f50 = 0x400;
    local_4i->f48 = 0x400;
    local_4i->f60 = 0;
    local_4i->f62 = 0;
    local_4i->f64 = 0;
    local_4i = (S_0060631A_m4 *)D_00CB02F0;
    local_4i->f50 = 0x400;
    local_4i->f48 = 0x400;
    local_4i->f60 = 0;
    local_4i->f62 = 0;
    local_4i->f64 = 0;
}

/* @draft 0x006063BE ff7 func_006063BE */
void func_006063BE(void)
{
    S_006063BE_m8 *local_8a;
    S_006063BE_m4 *local_4i;

    if (D_00C5202C != -1) {
        local_4i = (S_006063BE_m4 *)D_00CB03E0;
        local_8a = (S_006063BE_m8 *)(D_00C5202C * 120 + (int)&D_00CAE388[0].f00);
        local_4i->f48 = local_8a->f48;
        local_4i->f4A = local_8a->f4A;
        local_4i->f4C = local_8a->f4C;
        local_4i->f50 = local_8a->f50;
        local_4i->f52 = local_8a->f52;
        local_4i->f54 = local_8a->f54;
        local_4i->f34 = local_8a->f34;
        local_4i->f4C -= 10;
        local_4i->f54 -= 10;
        local_4i->f52 -= D_008F7A98[local_8a->f06];
        local_4i->f60 = 0;
        local_4i->f62 = 0;
        local_4i->f64 = local_4i->f34;
        local_4i->f36 = 0;
        if (!D_00C53C90) {
            func_00605CC9(local_4i->f34, 100);
            local_4i->f26 = local_4i->f48 + D_00C6697C;
            local_4i->f28 = local_4i->f4A + D_00C66980;
            func_005FC49B(local_4i->f48, local_4i->f4A, local_4i->f26, local_4i->f28);
            local_4i->f58 = D_00C6697C;
            local_4i->f5A = D_00C66980;
        }
    } else {
        func_0060631A();
    }
    if (D_00C53C90 == 8 || D_00C53C90 == 16) {
        local_8a = (S_006063BE_m8 *)(D_00C5202C * 120 + (int)&D_00CAE388[0].f00);
        switch (local_8a->f06) {
        case 5:
            local_4i = (S_006063BE_m4 *)D_00CB0368;
            local_4i->f2B = 0;
            func_00606A0F((int)local_4i, 1);
            local_4i->f70 = D_00C66958 / D_00C644E8;
            break;
        case 6:
            local_4i = (S_006063BE_m4 *)D_00CB0368;
            local_4i->f2B = 0;
            func_00606A0F((int)local_4i, 1);
            local_4i->f70 = D_00C66958 / D_00C644E8 * 100 / 75;
            break;
        case 7:
            local_4i = (S_006063BE_m4 *)D_00CB02F0;
            local_4i->f2B = 1;
            func_00606A0F((int)local_4i, 2);
            break;
        default:
            local_4i = (S_006063BE_m4 *)D_00CB02F0;
            local_4i->f2B = 1;
            func_00606A0F((int)local_4i, 2);
        }
        local_4i->f48 = local_8a->f48;
        local_4i->f4A = local_8a->f4A;
        local_4i->f4C = local_8a->f4C;
        local_4i->f50 = local_8a->f50;
        local_4i->f52 = local_8a->f52;
        local_4i->f54 = local_8a->f54;
        local_4i->f34 = local_8a->f34;
        local_4i->f4C -= 10;
        local_4i->f54 -= 10;
        local_4i->f60 = 0x400;
        local_4i->f62 = 0;
        local_4i->f64 = 0;
        local_4i->f36 = 0;
        if (((int)local_4i - (int)&D_00CAE388[0].f00) / 120 == 68) {
            local_4i->f62 = local_8a->f34;
        } else {
            func_00605CC9(local_8a->f36, D_00CADEB8);
            local_4i->f50 = local_8a->f50 + D_00C6697C;
            local_4i->f52 = local_8a->f52 + D_00C66980 + (-40);
            if (local_8a->f06 == 8) {
                local_4i->f68 = D_00C66958 / D_00C644E8 * 2;
            } else {
                local_4i->f68 = D_00C66958 / D_00C644E8;
            }
        }
    }
}

/* @draft 0x006067AE ff7 func_006067AE */
void func_006067AE(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_00607093_8 *local_4i;

    D_00CADD48->f04 = 0;
    D_00CADD48->f03 = 0;
    D_00CADD48->f02 = 0;
    D_00CADD48->f01 = 0;
    local_8 = 0;
    local_Cb[1] = local_8;
    local_Cb[0] = local_Cb[1];
    local_4i = (S_00607093_8 *)D_00CB03E0;
    D_00CADD48->f00 = 26;
    func_00607093(local_4i, D_00CADD48, 69, (S_00607093_14 *)(int)local_Cb);
    local_4i = (S_00607093_8 *)D_00CB0368;
    D_00CADD48->f00 = 27;
    func_00607093(local_4i, D_00CADD48, 68, (S_00607093_14 *)(int)local_Cb);
    local_4i->f2B = 0;
    func_00606A0F((int)local_4i, 1);
    local_4i = (S_00607093_8 *)D_00CB02F0;
    D_00CADD48->f00 = 27;
    func_00607093(local_4i, D_00CADD48, 67, (S_00607093_14 *)(int)local_Cb);
    local_4i->f2B = 1;
    func_00606A0F((int)local_4i, 2);
    func_0060631A();
}

/* @draft 0x0060689D ff7 func_0060689D */
u16 func_0060689D(S_00607093_8 *arg0, s16 arg1)
{
    s16 local_10g[4];
    u16 local_8;
    S_00607093_8 *local_4i;

    local_8 = func_00607487(40, 69);
    if (local_8 != 0xffff) {
        local_4i = (S_00607093_8 *)(local_8 * 120 + (int)&D_00CAE388[0].f00);
        D_00CADD48->f00 = arg1;
        D_00CADD48->f04 = 0;
        D_00CADD48->f03 = 0;
        D_00CADD48->f02 = 0;
        D_00CADD48->f01 = 0;
        local_10g[0] = D_00CADD48->f01;
        local_10g[1] = D_00CADD48->f02;
        func_00607093(local_4i, D_00CADD48, local_8, (S_00607093_14 *)(int)local_10g);
        local_4i->f48 = arg0->f48;
        local_4i->f4A = arg0->f4A;
        local_4i->f4C = arg0->f4C;
        local_4i->f50 = arg0->f50;
        local_4i->f52 = arg0->f52;
        local_4i->f54 = arg0->f54;
        local_4i->f34 = arg0->f34;
        return local_8;
    }
    return 0xffff;
}
