#include "game.h"

/* @draft 0x0058E2E0 ff7 func_0058E2E0 */
void func_0058E2E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BBCFB8) {
        local_E4o = 14;
        local_4i = (S_00428FFC_mC *)D_008AA468;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/SIVA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BBCFB8, local_18e);
        func_0073F54D(D_008AA450);
    }
}

/* @draft 0x0058E381 ff7 func_0058E381 */
int func_0058E381(int arg0, int arg1)
{
    func_0058E2E0();
    D_00BBCFC4 = 0;
    D_00BBCFC2 = D_00BBCFC4;
    D_00BBCFC0 = D_00BBCFC2;
    D_00BB009C = 0;
    D_00BB009A = D_00BB009C;
    D_00BB0098 = D_00BB009A;
    D_00BB50F4 = (S_0044246C_m50 *)D_00D7FB00;
    D_00BBCFC8 = 0;
    D_00BBB0FA = 0;
    D_00BBB0F6 = D_00BBB0FA;
    D_00BBB0F2 = D_00BBB0F6;
    D_00BBCFCC = 0;
    D_00BBCFD0 = 0;
    D_008AE260 = 0;
    D_008AE262 = 0xf448;
    D_008AE264 = 0;
    func_0058E448(arg0, arg1);
    return 0;
}

/* @draft 0x0058E448 ff7 func_0058E448 */
void func_0058E448(int arg0, int arg1)
{
    int unused_14a[3];
    int local_8;
    s16 local_4i;

    func_005BFE39(D_00BB50E4 = arg0, (S_005BFE39_C *)(int)&local_8);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00BBCFC2 = 0x800;
        D_00BBB0FA = local_4i + 0x1388;
    } else {
        D_00BBB0FA = local_4i - 0x1388;
    }
    func_00662598((P_009E5084 *)&D_00BBCFC0, (S_005D2B8F_C *)D_00BBB0E0);
    func_0058F5EC();
    func_005BEBC0((int)func_005924A8);
    if (rand() & 0x100) {
        func_0058E53D((int)D_008AE268, (int)D_00BBB0E0, arg1);
    } else {
        func_0058E53D((int)D_008AE340, (int)D_00BBB0E0, arg1);
    }
    func_005BEBC0((int)func_0058F6FE);
    func_0058F620();
    func_005BEBC0((int)func_0058F653);
    D_00BEE214 |= 8;
}

/* @draft 0x0058E53D ff7 func_0058E53D */
void func_0058E53D(int arg0, int arg1, int arg2)
{
    S_0058E53D_m4 *local_4i;

    local_4i = (S_0058E53D_m4 *)(func_005BEBC0((int)func_0058E57D) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0058E57D ff7 func_0058E57D */
void func_0058E57D(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_0058E57D_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_0058E57D_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_0058E57D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_0058E57D_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00BBC87A = 0;
            D_00BB49A2 = 0;
            D_00BBC884 = 0xffff;
            D_00BB49AC = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00BBC87A || !D_00BB49A2) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00BB50F8 = (P_00BB50F8 *)&D_00BBC878;
                D_00BB5100 = (P_00BB5100 *)&D_00BB49A0;
            } else {
                D_00BB50F8 = (P_00BB50F8 *)&D_00BB49A0;
                D_00BB5100 = (P_00BB5100 *)&D_00BBC878;
            }
            D_00BB50F8->f00 = local_12C & ~0xc0;
            switch ((u32)D_00BB50F8->f00) {
            case 0:
                D_00BB50F8->f02 = func_0058F4D3((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00BB50F8->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BB50F8->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BB50F8->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00BB50F8->f02 = func_0058F4D3((int *)((int)local_Ci + 12));
                D_00BB50F8->f20 = (*local_Ci->f0C - D_00BB50F8->f10) / D_00BB50F8->f02;
                local_Ci->f0C++;
                D_00BB50F8->f22 = (*local_Ci->f0C - D_00BB50F8->f12) / D_00BB50F8->f02;
                local_Ci->f0C++;
                D_00BB50F8->f24 = (*local_Ci->f0C - D_00BB50F8->f14) / D_00BB50F8->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00BB5100->f10 - D_00BB50F8->f10;
                local_18e->f02 = D_00BB5100->f12 - D_00BB50F8->f12;
                local_18e->f04 = D_00BB5100->f14 - D_00BB50F8->f14;
                D_00BB50F8->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00BB50F8 + 24) = *(Block8 *)((char *)D_00BB50F8 + 16);
                D_00BB50F8->f02 = func_0058F4D3((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BB50F8->f20 = (local_18e->f00 - D_00BB50F8->f10) / D_00BB50F8->f02;
                D_00BB50F8->f22 = (local_18e->f02 - D_00BB50F8->f12) / D_00BB50F8->f02;
                D_00BB50F8->f24 = (local_18e->f04 - D_00BB50F8->f14) / D_00BB50F8->f02;
                switch (D_00BB5100->f00) {
                case 2:
                    local_20f->f00 = D_00BB5100->f10 + D_00BB5100->f20 * D_00BB5100->f02;
                    local_20f->f02 = D_00BB5100->f12 + D_00BB5100->f22 * D_00BB5100->f02;
                    local_20f->f04 = D_00BB5100->f14 + D_00BB5100->f24 * D_00BB5100->f02;
                    break;
                default:
                    local_20f->f00 = D_00BB5100->f10;
                    local_20f->f02 = D_00BB5100->f12;
                    local_20f->f04 = D_00BB5100->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00BB50F8->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00BB50F8->f04) / D_00BB50F8->f02;
                break;
            case 4:
                D_00BB50F8->f02 = func_0058F4D3((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00BB50F8->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00BB50F8->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00BB50F8->f14;
                local_Ci->f0C++;
                D_00BB50F8->f18 = (local_18e->f00 - D_00BB50F8->f20 * D_00BB50F8->f02) * 2 / (D_00BB50F8->f02 * D_00BB50F8->f02);
                D_00BB50F8->f1A = (local_18e->f02 - D_00BB50F8->f22 * D_00BB50F8->f02) * 2 / (D_00BB50F8->f02 * D_00BB50F8->f02);
                D_00BB50F8->f1C = (local_18e->f04 - D_00BB50F8->f24 * D_00BB50F8->f02) * 2 / (D_00BB50F8->f02 * D_00BB50F8->f02);
                break;
            case 5:
                D_00BB50F8->f02 = func_0058F4D3((int *)((int)local_Ci + 12));
                D_00BB50F8->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BB50F8->f04 = 0;
                D_00BB50F8->f08 = 0x1000 / D_00BB50F8->f02;
                D_00BB50F8->f18 = D_00BB50F8->f10;
                D_00BB50F8->f1A = D_00BB50F8->f12;
                D_00BB50F8->f1C = D_00BB50F8->f14;
                D_00BB50F8->f20 = *local_Ci->f0C - D_00BB50F8->f10;
                local_Ci->f0C++;
                D_00BB50F8->f22 = *local_Ci->f0C - D_00BB50F8->f12;
                local_Ci->f0C++;
                D_00BB50F8->f24 = *local_Ci->f0C - D_00BB50F8->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00BB50F8->f0C = *local_Ci->f0C++)) {
                    D_00BB50F8->f0C = local_Ci->f14;
                }
                D_00BB50F8->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00BB50F8->f0C = 0xffff;
                break;
            case 9:
                D_00BB50F8->f02 = func_0058F4D3((int *)((int)local_Ci + 12));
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
        D_00BB50F8 = (P_00BB50F8 *)&D_00BBC878;
        D_00BB5100 = (P_00BB5100 *)&D_00BB49A0;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00BB50F8->f00) {
            case 0:
                break;
            case 4:
                D_00BB50F8->f20 += D_00BB50F8->f18;
                D_00BB50F8->f22 += D_00BB50F8->f1A;
                D_00BB50F8->f24 += D_00BB50F8->f1C;
            case 2:
                D_00BB50F8->f10 += D_00BB50F8->f20;
                D_00BB50F8->f12 += D_00BB50F8->f22;
                D_00BB50F8->f14 += D_00BB50F8->f24;
                break;
            case 3:
                D_00BB50F8->f18 += D_00BB50F8->f20;
                D_00BB50F8->f1A += D_00BB50F8->f22;
                D_00BB50F8->f1C += D_00BB50F8->f24;
                D_00BB50F8->f04 += D_00BB50F8->f08;
                local_8h->f00 = D_00BB5100->f10 - D_00BB50F8->f18;
                local_8h->f04 = D_00BB5100->f12 - D_00BB50F8->f1A;
                local_8h->f08 = D_00BB5100->f14 - D_00BB50F8->f1C;
                func_00663433(local_8h, local_18e);
                D_00BB50F8->f10 = D_00BB5100->f10 - (local_18e->f00 * D_00BB50F8->f04 >> 12);
                D_00BB50F8->f12 = D_00BB5100->f12 - (local_18e->f02 * D_00BB50F8->f04 >> 12);
                D_00BB50F8->f14 = D_00BB5100->f14 - (local_18e->f04 * D_00BB50F8->f04 >> 12);
                break;
            case 5:
                D_00BB50F8->f04 += D_00BB50F8->f08;
                local_4i = D_00BB50F8->f04;
                local_4i = func_0058F50D(local_4i, D_00BB50F8->f28);
                D_00BB50F8->f10 = D_00BB50F8->f18 + (D_00BB50F8->f20 * local_4i >> 12);
                D_00BB50F8->f12 = D_00BB50F8->f1A + (D_00BB50F8->f22 * local_4i >> 12);
                D_00BB50F8->f14 = D_00BB50F8->f1C + (D_00BB50F8->f24 * local_4i >> 12);
            }
            D_00BB50F8->f02--;
            D_00BB50F8 = (P_00BB50F8 *)&D_00BB49A0;
            D_00BB5100 = (P_00BB5100 *)&D_00BBC878;
        }
    }
    if (!D_00DB2454) {
        if (local_Ci->f10) {
            if (D_00BBC878 != 9) {
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
                if (D_00BBC884 == -1) {
                    func_0066298C((P_009E5084 *)&D_00BBC888, local_8h, (int *)(int)&local_10a);
                    D_00BE3808 = local_8h->f00;
                    D_00BE380A = local_8h->f04;
                    D_00BE380C = local_8h->f08;
                } else {
                    func_0066189E((P_009E5084 *)&D_00BBC888, local_8h);
                    if (D_00BBC886 != -1) {
                        func_005D2D70(D_00BBC884, D_00BBC886, (P_00BADF18 *)local_18e);
                    } else {
                        local_18e->f00 = D_00BD2828[D_00BBC884].f166;
                        local_18e->f02 = D_00BD2828[D_00BBC884].f168;
                        local_18e->f04 = D_00BD2828[D_00BBC884].f16A;
                    }
                    D_00BE3808 = local_8h->f00 + local_18e->f00;
                    D_00BE380A = local_8h->f04 + local_18e->f02;
                    D_00BE380C = local_8h->f08 + local_18e->f04;
                    func_00663133(local_Ci->f10);
                    func_006631C7((S_00660E0B_8 *)local_Ci->f10);
                }
            }
            if (D_00BB49A0 != 9) {
                if (D_00BB49AC == -1) {
                    func_0066298C((P_009E5084 *)&D_00BB49B0, local_8h, (int *)(int)&local_10a);
                    D_00BEC850 = local_8h->f00;
                    D_00BEC852 = local_8h->f04;
                    D_00BEC854 = local_8h->f08;
                } else {
                    func_0066189E((P_009E5084 *)&D_00BB49B0, local_8h);
                    if (D_00BB49AE != -1) {
                        func_005D2D70(D_00BB49AC, D_00BB49AE, (P_00BADF18 *)local_18e);
                    } else {
                        local_18e->f00 = D_00BD2828[D_00BB49AC].f166;
                        local_18e->f02 = D_00BD2828[D_00BB49AC].f168;
                        local_18e->f04 = D_00BD2828[D_00BB49AC].f16A;
                    }
                    D_00BEC850 = local_8h->f00 + local_18e->f00;
                    D_00BEC852 = local_8h->f04 + local_18e->f02;
                    D_00BEC854 = local_8h->f08 + local_18e->f04;
                }
            }
        } else {
            if (D_00BBC878 != 9) {
                *(int *)&D_00BE3808 = D_00BBC888;
                *(int *)&D_00BE380C = D_00BBC88C;
            }
            if (D_00BB49A0 != 9) {
                *(int *)&D_00BEC850 = D_00BB49B0;
                *(int *)&D_00BEC854 = D_00BB49B4;
            }
        }
    }
}

/* @draft 0x0058F4D3 ff7 func_0058F4D3 */
s16 func_0058F4D3(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00BB494E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0058F50D ff7 func_0058F50D */
int func_0058F50D(int arg0, int arg1)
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

/* @draft 0x0058F5EC ff7 func_0058F5EC */
void func_0058F5EC(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00BB5108[local_4i].f02 = 0;
    }
}

/* @draft 0x0058F620 ff7 func_0058F620 */
void func_0058F620(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 500; local_4i++) {
        D_00BAF8C8[local_4i] = 0;
    }
}

/* @draft 0x0058F653 ff7 func_0058F653 */
void func_0058F653(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 500; local_Cb++) {
        if (D_00BAF8C8[local_Cb]) {
            ((int (*)(int))D_00BAF8C8[local_Cb])(local_Cb * 12 + (int)&D_00BBB108[0].f00);
            if (D_00BBB108[local_Cb].f00 == -1) {
                D_00BAF8C8[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x0058F6FE ff7 func_0058F6FE */
void func_0058F6FE(void)
{
    int local_44g;
    S_0058F6FE_m40 *local_40f;
    int local_3Cg;
    int unused_38l[3];
    S_0058F6FE_m2C *local_2Cd;
    int unused_28h[9];
    int local_4i;

    local_2Cd = (S_0058F6FE_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44g = (int)D_00BD78EC;
    if (!(D_00BB4974 & 1)) {
        D_00BB4974 |= 1;
        D_00BBB100 = (P_00BBB100 *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00BBB0E0, (S_00660E0B_8 *)D_00BB4978);
    func_00429328(3, 47, (S_00663133_8 *)(local_44g + 0xb00));
    func_005D29A0((S_005D29A0_8 *)D_00BB4978, (S_00663133_8 *)(local_44g + 0xb00), (S_00663133_8 *)((int)D_00BBB100 + 8));
    func_006617FF((S_005D2B8F_C *)((int)D_00BBB100 + 8), (P_009E5084 *)D_008AE568, (P_00BADF18 *)D_00BBB100);
    D_00BB63C8 = D_00BBB100->f00 + D_00BBB100->f1A;
    D_00BB63CA = D_00BBB100->f02 + D_00BBB100->f1E;
    D_00BB63CC = D_00BBB100->f04 + D_00BBB100->f22;
    if (D_00DB2454) {
    } else {
        local_4i = local_2Cd->f02;
        if (local_4i < 5) {
            func_005BFBD5(0x800, 5);
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
        } else {
            local_4i -= 5;
            if (local_4i < 30) {
                if (!local_4i) {
                    func_0058FB7E((P_00BAF8BC *)D_008AE418);
                    func_005BEBC0((int)func_0058FB8B);
                    local_40f = (S_0058F6FE_m40 *)(func_005BEBC0((int)func_00590781) * 32 + (int)&D_00BECDC8[0].f00);
                    local_40f->f04 = 0;
                    local_40f->f06 = 0;
                    local_40f->f08 = 0;
                }
                if (!local_4i) {
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 30;
                if (local_4i < 30) {
                } else {
                    local_4i -= 30;
                    if (local_4i < 20) {
                    } else {
                        local_4i -= 20;
                        if (local_4i < 25) {
                            if (!local_4i) {
                                func_005BFF63(33, 64, 1);
                            }
                        } else {
                            local_4i -= 25;
                            if (local_4i < 10) {
                                if (!local_4i) {
                                    func_0058FB7E((P_00BAF8BC *)D_008AE440);
                                    func_005BEBC0((int)func_00592364);
                                }
                            } else {
                                local_4i -= 10;
                                if (local_4i < 0) {
                                } else {
                                    local_4i = local_4i;
                                    if (local_4i < 50) {
                                        if (!local_4i) {
                                            local_40f = (S_0058F6FE_m40 *)(func_005BEBC0((int)func_005908A1) * 32 + (int)&D_00BECDC8[0].f00);
                                        }
                                    } else {
                                        local_4i -= 50;
                                        if (local_4i < 30) {
                                            if (!local_4i) {
                                                func_0058FB7E((P_00BAF8BC *)D_008AE480);
                                                local_40f = (S_0058F6FE_m40 *)(func_005BEBC0((int)func_00590CFA) * 32 + (int)&D_00BECDC8[0].f00);
                                            }
                                            if (!local_4i) {
                                                func_005BFF63(34, 64, 2);
                                                func_0073BF7B(612, 0);
                                                func_0073BF7B(613, 0);
                                                func_0073BF7B(614, 0);
                                            }
                                        } else {
                                            local_4i -= 30;
                                            if (local_4i < 35) {
                                                if (!local_4i) {
                                                    local_40f = (S_0058F6FE_m40 *)(func_005BEBC0((int)func_005912BF) * 32 + (int)&D_00BECDC8[0].f00);
                                                    local_40f = (S_0058F6FE_m40 *)(func_005BEBC0((int)func_00591FD3) * 32 + (int)&D_00BECDC8[0].f00);
                                                }
                                                if (!local_4i) {
                                                    func_005BFF63(34, 64, 3);
                                                    func_0073BF7B(615, 1);
                                                    func_0073BF7B(616, 1);
                                                }
                                            } else {
                                                local_4i -= 35;
                                                if (local_4i < 20) {
                                                    if (!local_4i) {
                                                        for (local_3Cg = 0; local_3Cg < 10; local_3Cg++) {
                                                            if (D_00BB50E4 & 1 << local_3Cg) {
                                                                func_005C00C8(local_3Cg);
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    func_005BFBD5(0, 4);
                                                    D_00BEE214 = 0;
                                                    local_2Cd->f00 = 0xffff;
                                                    func_0073BF7B(617, 2);
                                                    func_0073BF7B(618, 2);
                                                    func_0073BF7B(619, 2);
                                                    func_0073BF7B(620, 3);
                                                    func_0073BF7B(621, 3);
                                                    func_0073BF7B(622, 3);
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
        local_2Cd->f02++;
    }
}

/* @draft 0x0058FB7E ff7 func_0058FB7E */
void func_0058FB7E(P_00BAF8BC *arg0)
{
    D_00BAF8BC = arg0;
}

/* @draft 0x0058FB8B ff7 func_0058FB8B */
void func_0058FB8B(void)
{
    int local_14i;
    S_0058FB8B_m10 *local_10d;
    int unused_C;
    S_0058FB8B_m8 *local_8f;
    int unused_4m;

    local_8f = (S_0058FB8B_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BB4964 & 1)) {
        D_00BB4964 |= 1;
        D_00BB4970 = (P_00BB4970 *)func_00660AC0(0);
    }
    if (!D_00DB2454) {
        if (local_8f->f02 < 165) {
            for (local_14i = 0; local_14i < 1; local_14i++) {
                D_00BB4970->f00 = rand() % 0x1770 - 0xbb8;
                D_00BB4970->f02 = 0xec78;
                D_00BB4970->f04 = rand() % 0x1770 - 0xbb8;
                local_10d = func_005904EC(D_00BB4970, (int)&D_00BB0098, 100);
                local_10d->f14 = (int)func_00590585;
            }
        }
        if (local_8f->f02 >= 105 && local_8f->f02 < 165) {
            for (local_14i = 0; local_14i < 5; local_14i++) {
                D_00BB4970->f00 = rand() % 0x2710 - 0x1388;
                D_00BB4970->f02 = rand() % 0x2710 - 0x1b58;
                D_00BB4970->f04 = rand() % 0x2710 - 0x1388;
                local_10d = func_005904EC(D_00BB4970, (int)&D_00BB0098, 20);
                local_10d->f14 = (int)func_005906C7;
            }
        }
        local_8f->f02++;
    }
    if (!func_0058FD4E()) {
        local_8f->f00 = 0xffff;
    }
}

/* @draft 0x0058FD4E ff7 func_0058FD4E */
int func_0058FD4E(void)
{
    int local_1Ck;
    int unused_18a;
    int local_14e;
    int local_10;
    S_0058FD4E_mC *local_Cj;
    int unused_8l[2];

    local_1Ck = 0;
    local_Cj = (S_0058FD4E_mC *)func_00660AC0(0);
    local_14e = (int)local_Cj + 8;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    for (local_10 = 0; local_10 < 200; local_10++) {
        if (D_00BB5108[local_10].f02) {
            if (!D_00DB2454) {
                func_0058FFCB((S_0058FFCB_8 *)(local_10 * 24 + (int)&D_00BB5108[0].f00));
            }
            local_Cj->f00 = D_00BB5108[local_10].f04 + D_00BB5108[local_10].f0C;
            local_Cj->f02 = D_00BB5108[local_10].f06 + D_00BB5108[local_10].f0E;
            local_Cj->f04 = D_00BB5108[local_10].f08 + D_00BB5108[local_10].f10;
            ((int (*)(int, int, int))D_00BB5108[local_10].f14)((int)local_Cj, local_10 * 24 + (int)&D_00BB5108[0].f04, D_00BB5108[local_10].f02);
            if (!D_00DB2454) {
                *(Block8 *)((char *)D_00BB5108 + local_10 * 24 + 4) = *(Block8 *)local_Cj;
                D_00BB5108[local_10].f0C -= D_00BB5108[local_10].f0C >> 2;
                D_00BB5108[local_10].f0E -= D_00BB5108[local_10].f0E >> 2;
                D_00BB5108[local_10].f10 -= D_00BB5108[local_10].f10 >> 2;
                D_00BB5108[local_10].f02--;
                if (D_00BB5108[local_10].f04 > 0x4e20 || (D_00BB5108[local_10].f04 < -0x4e20 || (D_00BB5108[local_10].f08 > 0x4e20 || (D_00BB5108[local_10].f08 < -0x4e20 || D_00BB5108[local_10].f06 > 0)))) {
                    D_00BB5108[local_10].f02 = 0;
                }
            }
            local_1Ck++;
        }
    }
    return local_1Ck;
}

/* @draft 0x0058FFCB ff7 func_0058FFCB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0058FFCB(S_0058FFCB_8 *arg0)
{
    P_00A21A58 *local_1Ck;
    int local_18f;
    int local_14d;
    P_009E5084 *local_10c;
    int local_Ch;
    int local_8g;
    P_00A97BB4 *local_4i;

    local_10c = (P_009E5084 *)func_00660AC0(0);
    local_1Ck = (P_00A21A58 *)((int)local_10c + 8);
    local_4i = (P_00A97BB4 *)((int)local_1Ck + 16);
    local_14d = 0;
    while (*(s16 *)((char *)D_00BAF8BC + local_14d * 20) != -1) {
        if (arg0->f00 & 1 << local_14d) {
            switch (*(s16 *)((char *)D_00BAF8BC + local_14d * 20)) {
            case 0:
                break;
            case 1:
                local_1Ck->f00 = arg0->f04 - *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 4);
                local_1Ck->f04 = arg0->f06 - *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 6);
                local_1Ck->f08 = arg0->f08 - *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 8);
                while (abs(local_1Ck->f00) > 0x7fff || (abs(local_1Ck->f04) > 0x7fff || abs(local_1Ck->f08) > 0x7fff)) {
                    local_1Ck->f00 /= 2;
                    local_1Ck->f04 /= 2;
                    local_1Ck->f08 /= 2;
                    local_Ch++;
                }
                local_8g = func_00663433(local_1Ck, local_10c);
                if (local_8g > 0) {
                    local_18f = local_10c->f00 * *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 12) + local_10c->f02 * *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 14) + local_10c->f04 * *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 16);
                    if (local_18f > 0) {
                        local_18f = (local_18f >> 8) / func_006631F6(local_8g);
                        arg0->f0C += (*(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 12) + local_10c->f00) * local_18f >> 10;
                        arg0->f0E += (*(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 14) + local_10c->f02) * local_18f >> 10;
                        arg0->f10 += (*(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 16) + local_10c->f04) * local_18f >> 10;
                    }
                }
                break;
            case 2:
                local_1Ck->f00 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 4) - arg0->f04;
                local_1Ck->f04 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 6) - arg0->f06;
                local_1Ck->f08 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 8) - arg0->f08;
                func_00663433(local_1Ck, local_10c);
                arg0->f0C += local_10c->f00 * *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 12) >> 12;
                arg0->f0E += local_10c->f02 * *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 14) >> 12;
                arg0->f10 += local_10c->f04 * *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 16) >> 12;
                break;
            case 3:
                arg0->f0C += *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 12);
                arg0->f0E += *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 14);
                arg0->f10 += *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 16);
                break;
            case 4:
                local_1Ck->f00 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 4) - arg0->f04;
                local_1Ck->f04 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 6) - arg0->f06;
                local_1Ck->f08 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 8) - arg0->f08;
                func_00663370(local_1Ck, local_1Ck);
                local_4i->f00 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 12);
                local_4i->f04 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 14);
                local_4i->f08 = *(s16 *)((char *)D_00BAF8BC + local_14d * 20 + 16);
                func_0066365F((P_00A97BB4 *)local_1Ck, local_4i, local_1Ck);
                arg0->f0C += local_1Ck->f00 >> 4;
                arg0->f0E += local_1Ck->f04 >> 4;
                arg0->f10 += local_1Ck->f08 >> 4;
            }
        }
        local_14d++;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005904EC ff7 func_005904EC */
S_0058FB8B_m10 *func_005904EC(P_00BB4970 *arg0, int arg1, s16 arg2)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00BB5108[local_4i].f02) {
            *(Block8 *)((char *)D_00BB5108 + local_4i * 24 + 4) = *(Block8 *)arg0;
            *(Block8 *)((char *)D_00BB5108 + local_4i * 24 + 12) = *(Block8 *)arg1;
            D_00BB5108[local_4i].f00 = 0xffff;
            D_00BB5108[local_4i].f02 = arg2;
            return (S_0058FB8B_m10 *)(local_4i * 24 + (int)&D_00BB5108[0].f00);
        }
    }
    return 0;
}

/* @draft 0x00590585 ff7 func_00590585 */
void func_00590585(P_009E5084 *arg0)
{
    D_008AE4A8 = func_00688985(11, D_00BBCFB8);
    D_008AE4AC = func_00688945(11, D_00BBCFB8);
    func_005905EC(arg0, 0x1000, 0);
    D_00BB50F4 = func_005D1F6B((S_005D1F6B_8 *)&D_008AE4A8, D_00BD27D8 + 112, 12, D_00BB50F4);
}

/* @draft 0x005905EC ff7 func_005905EC */
int func_005905EC(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00BBCFE8 = arg1;
    D_00BBCFE0 = D_00BBCFE8;
    D_00BBCFD8 = D_00BBCFE0;
    func_00663133((S_00663133_8 *)D_00BB4978);
    func_006631C7((S_00660E0B_8 *)D_00BB4978);
    func_0066298C(arg0, (P_00A21A58 *)&D_00BBCFEA, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00BBCFEA, (P_00A21A58 *)(int)&local_14i);
        D_00BBCFEA += local_14i * arg2 >> 12;
        D_00BBCFEE += local_10d * arg2 >> 12;
        D_00BBCFF2 += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00BBCFD8);
    func_006631C7((S_00660E0B_8 *)&D_00BBCFD8);
    return (int)&D_00BBCFD8;
}

/* @draft 0x005906C7 ff7 func_005906C7 */
void func_005906C7(P_00A9D7E0 *arg0, int arg1, int arg2)
{
    S_0044246C_m50 *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_14i = D_00BB50F4;
    func_00663133((S_00663133_8 *)D_00BB4978);
    func_006631C7((S_00660E0B_8 *)D_00BB4978);
    func_00666D40();
    local_10d = func_00667605(arg0, (int)&local_4i, (int *)(int)&local_Cf);
    if (!(local_Cf & 0x60000)) {
        local_14i->f00 = 0x3000000;
        local_8f = (20 - arg2) * 8 + 20;
        local_8f = local_8f | local_8f * 256 | local_8f << 16;
        local_14i->f04 = local_8f | 0x62000000;
        local_14i->f0C = 0x20002;
        func_006669F7(0.0f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)local_14i);
    }
}

/* @draft 0x00590781 ff7 func_00590781 */
void func_00590781(void)
{
    int local_Cb;
    S_00590781_m8 *local_8;
    int local_4i;

    local_8 = (S_00590781_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008AE4B8 = func_00688905(6, D_00BBCFB8);
    local_4i = local_8->f02;
    if (local_4i < 30) {
        local_Cb = (local_4i << 12) / 30;
        D_008AE4C2 = 0x1000 - local_Cb;
    } else {
        local_4i -= 30;
        if (local_4i < 50) {
            D_008AE4C2 = 0;
        } else {
            local_4i -= 50;
            if (local_4i < 20) {
                local_Cb = (local_4i << 12) / 20;
                D_008AE4C2 = local_Cb;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    func_005905EC((P_009E5084 *)((int)local_8 + 4), 0x3000, 500);
    func_00662E1F(0, 0, 0);
    D_00BB50F4 = func_005D1B14((S_005D1B14_8 *)&D_008AE4B8, D_00BD27D8 + 0x4084, 0, D_00BB50F4);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x005908A1 ff7 func_005908A1 */
void func_005908A1(void)
{
    S_005908A1_m8 *local_8a;
    S_005908A1_m4 *local_4i;

    local_4i = (S_005908A1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_005908A1_m8 *)(func_005BEBC0((int)func_005909C4) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = 0;
            local_8a->f06 = 0xf448;
            local_8a->f08 = 1000;
        }
        if (!(local_4i->f02 % 4)) {
            local_8a = (S_005908A1_m8 *)(func_005BEBC0((int)func_00590AFE) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = D_00BB63C8;
            local_8a->f06 = D_00BB63CA;
            local_8a->f08 = D_00BB63CC;
            local_8a->f0C = rand() & 0xfff;
            local_8a->f0E = rand() & 0xfff;
            local_8a->f10 = rand() & 0xfff;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005909C4 ff7 func_005909C4 */
void func_005909C4(void)
{
    int local_10i;
    S_005909C4_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_005909C4_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008AE4C8 = func_00688905(7, D_00BBCFB8);
    local_8e = local_Cd->f02;
    if (local_8e < 50) {
        local_10i = (local_8e << 12) / 50;
        local_4i = (local_10i * 0xb80 >> 12) + 128;
        D_008AE4D2 = 0;
    } else {
        local_8e -= 50;
        if (local_8e < 15) {
            local_10i = (local_8e << 12) / 15;
            D_008AE4D2 = local_10i;
            local_10i = func_0058F50D(local_10i, 960);
            local_4i = (local_10i * 0x3400 >> 12) + 0xc00;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_005905EC((P_009E5084 *)&D_00BB63C8, local_4i, -500);
    func_00662E1F(0, 0, 0);
    D_00BB50F4 = func_005D1B14((S_005D1B14_8 *)&D_008AE4C8, D_00BD27D8 + 112, 12, D_00BB50F4);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x00590AFE ff7 func_00590AFE */
void func_00590AFE(void)
{
    int local_Cb;
    S_00590AFE_m8 *local_8;
    int local_4i;

    local_8 = (S_00590AFE_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BB50E8 & 1)) {
        D_00BB50E8 |= 1;
        D_00BB49CC = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_008AE4D8 = func_00688905(8, D_00BBCFB8);
    local_4i = local_8->f02;
    if (local_4i < 8) {
        local_Cb = (local_4i << 12) / 8;
        D_008AE4E2 = 0x1000 - local_Cb;
    } else {
        local_4i -= 8;
        if (local_4i < 2) {
            D_008AE4E2 = 0;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00BB49CC + 16));
    D_00BB49CC->f22 = D_00BB63C8;
    D_00BB49CC->f26 = D_00BB63CA;
    D_00BB49CC->f2A = D_00BB63CC;
    local_Cb = (local_8->f02 << 12) / 10;
    D_00BB49CC->f08 = (local_Cb * -0x3000 >> 12) + 0x3000;
    D_00BB49CC->f04 = D_00BB49CC->f08;
    D_00BB49CC->f00 = D_00BB49CC->f04;
    func_00662E50((S_005D2B8F_C *)((int)D_00BB49CC + 16), D_00BB49CC);
    func_00661945((S_005D2B8F_C *)D_00BB4978, (char *)((int)D_00BB49CC + 16), (S_00660E0B_8 *)((int)D_00BB49CC + 16));
    func_00663133((S_00663133_8 *)((int)D_00BB49CC + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00BB49CC + 16));
    func_00662E1F(0, 0, 0);
    D_00BB50F4 = func_005D1B14((S_005D1B14_8 *)&D_008AE4D8, D_00BD27D8 + 112, 12, D_00BB50F4);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00590CFA ff7 func_00590CFA */
void func_00590CFA(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_00590CFA_mC *local_Cg;
    int local_8g;
    S_00590CFA_m4 *local_4i;

    local_4i = (S_00590CFA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BB50E0 & 1)) {
        D_00BB50E0 |= 1;
        D_00BB496C = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    local_8g = (local_4i->f02 * 0x400 & 0xff) + 0x400;
    while (local_8g >= 256) {
        local_Cg = (S_00590CFA_mC *)(func_005BEBC0((int)func_00590F34) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cg->f04 = 0;
        local_Cg->f06 = 0xf448;
        local_Cg->f08 = 1000;
        D_00BB496C->f00 = rand() & 0xfff;
        D_00BB496C->f02 = 0x400;
        if (0) {
            local_10e = 512;
        } else {
            local_10e = rand() % 0x400 - 512;
        }
        D_00BB496C->f04 = local_10e;
        func_00662598(D_00BB496C, (S_005D2B8F_C *)((int)D_00BB496C + 8));
        if (0) {
            local_14g = 0x7d0;
        } else {
            local_14g = rand() % 500 + 0x5dc;
        }
        D_00BB496C->f00 = local_14g;
        D_00BB496C->f02 = 0;
        D_00BB496C->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00BB496C + 8), D_00BB496C, (P_00BADF18 *)((int)local_Cg + 12));
        func_005D2B8F((P_00A76A1C *)((int)local_Cg + 12), (S_005D2B8F_C *)(D_00BBCFCC * 30 + (int)D_00BB49D8));
        local_Cg->f14 = D_00BBCFCC * 30 + (int)D_00BB49D8;
        D_00BBCFCC = (D_00BBCFCC + 1) % 60;
        if (0) {
            local_18 = 256;
        } else {
            local_18 = rand() % 192 + 64;
        }
        local_Cg->f18 = local_18;
        local_8g -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 30) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00590F34 ff7 func_00590F34 */
void func_00590F34(void)
{
    int unused_10c;
    S_00590F34_mC *local_Cd;
    int unused_8h;
    S_00590F34_m4 *local_4i;

    local_4i = (S_00590F34_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BB63D0 & 1)) {
        D_00BB63D0 |= 1;
        D_00BBCFB4 = (P_00BBCFB4 *)func_00660AC0(0);
    }
    D_008AE4F8 = func_00688905(4, D_00BBCFB8);
    local_4i->f14->f12 = local_4i->f04;
    local_4i->f14->f16 = local_4i->f06;
    local_4i->f14->f1A = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BB4978, (char *)local_4i->f14, (S_00660E0B_8 *)((int)D_00BBCFB4 + 24));
    D_00BBCFB4->f10 = local_4i->f18;
    D_00BBCFB4->f0C = D_00BBCFB4->f10;
    D_00BBCFB4->f08 = D_00BBCFB4->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00BBCFB4 + 24), (P_00A97BB4 *)((int)D_00BBCFB4 + 8));
    func_00663133((S_00663133_8 *)((int)D_00BBCFB4 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00BBCFB4 + 24));
    D_00BB50F4 = func_005D1B14((S_005D1B14_8 *)&D_008AE4F8, D_00BD27D8 + 112, 12, D_00BB50F4);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f04 -= local_4i->f0C;
            local_4i->f06 -= local_4i->f0E;
            local_4i->f08 -= local_4i->f10;
            D_00BBCFC8 += 160;
            while (D_00BBCFC8 >= 256) {
                local_Cd = func_00591198((int)func_00591204);
                local_Cd->f04 = local_4i->f04 + rand() % 200 + (-100);
                local_Cd->f06 = local_4i->f06 + rand() % 200 + (-100);
                local_Cd->f08 = local_4i->f08 + rand() % 200 + (-100);
                D_00BBCFC8 -= 256;
            }
        }
    }
}

/* @draft 0x00591198 ff7 func_00591198 */
S_00590F34_mC *func_00591198(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 500; local_4i++) {
        if (!D_00BAF8C8[local_4i]) {
            D_00BAF8C8[local_4i] = arg0;
            D_00BBB108[local_4i].f00 = 0;
            D_00BBB108[local_4i].f02 = 0;
            return (S_00590F34_mC *)(local_4i * 12 + (int)&D_00BBB108[0].f00);
        }
    }
    return 0;
}

/* @draft 0x00591204 ff7 func_00591204 */
void func_00591204(S_00591204_8 *arg0)
{
    D_008AE4E8 = func_00688985(9, D_00BBCFB8);
    D_008AE4EC = func_00688945(9, D_00BBCFB8);
    func_005905EC((P_009E5084 *)((int)arg0 + 4), 0x2000, 0);
    D_008AE4F4 = arg0->f02;
    D_00BB50F4 = func_005D1F6B((S_005D1F6B_8 *)&D_008AE4E8, D_00BD27D8 + 112, 12, D_00BB50F4);
    if (!D_00DB2454 && D_008AE4E8) {
        arg0->f02++;
        if (arg0->f02 >= D_008AE4E8->f00->f04) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x005912BF ff7 func_005912BF */
void func_005912BF(void)
{
    S_005912BF_m10 *local_10i;
    int local_Cd;
    int local_8e;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cd = 0;
        for (local_8e = 0; local_8e < 4; local_8e++) {
            local_10i = (S_005912BF_m10 *)(func_005BEBC0((int)func_00591745) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = local_8e;
            local_10i->f08 = 0;
            local_10i->f06 = 0;
            local_10i->f04 = 0;
            local_10i->f0C = rand() % 256 - 128;
            local_10i->f0E = rand() % 256 - 128;
            local_10i->f10 = rand() % 256 - 128;
            func_005D2B8F((P_00A76A1C *)((int)&D_008AE508[0].f00 + local_8e * 8), (S_005D2B8F_C *)(local_8e * 30 + (int)D_00BB48D8));
            D_00BB48EA[local_8e].f00 = D_008AE508[local_8e].f00;
            D_00BB48EA[local_8e].f04 = D_008AE508[local_8e].f02;
            D_00BB48EA[local_8e].f08 = D_008AE508[local_8e].f04;
            local_10i->f14 = local_8e * 30 + (int)D_00BB48D8;
            local_10i->f1A = local_Cd;
            local_Cd = func_00591455((int *)D_008AE250[local_8e], local_Cd);
        }
        *local_4i = 0xffff;
    }
}

/* @draft 0x00591455 ff7 func_00591455 */
int func_00591455(int *arg0, int arg1)
{
    int local_20k;
    S_00591455_m1C *local_1Cl;
    int unused_18a;
    int local_14e;
    S_00591455_m10 *local_10c;
    int local_Ch;
    S_00591455_m8 *local_8g;
    S_00591455_m4 *local_4i;

    if (!(D_00BBCFB0 & 1)) {
        D_00BBCFB0 |= 1;
        D_00BB63D4 = func_00660AC0(192);
    }
    local_Ch = (int)arg0 + 4;
    local_1Cl = (S_00591455_m1C *)(local_Ch + *arg0);
    local_14e = local_1Cl->f00;
    *(int *)&local_1Cl += 4;
    for (local_20k = 0; local_20k < local_14e; local_20k++) {
        local_4i = (S_00591455_m4 *)(local_Ch + local_1Cl->f00);
        local_8g = (S_00591455_m8 *)(local_Ch + local_1Cl->f02);
        local_10c = (S_00591455_m10 *)(local_Ch + local_1Cl->f04);
        D_00BB63D8[arg1].f00 = (local_4i->f00 + local_8g->f00 + local_10c->f00) / 3;
        D_00BB63D8[arg1].f02 = (local_4i->f02 + local_8g->f02 + local_10c->f02) / 3;
        D_00BB63D8[arg1].f04 = (local_4i->f04 + local_8g->f04 + local_10c->f04) / 3;
        D_00BB63D4->f00 = local_8g->f00 - local_4i->f00;
        D_00BB63D4->f04 = local_8g->f02 - local_4i->f02;
        D_00BB63D4->f08 = local_8g->f04 - local_4i->f04;
        D_00BB63D4->f10 = (P_00824EA0 *)(local_10c->f00 - local_8g->f00);
        D_00BB63D4->f14 = local_10c->f02 - local_8g->f02;
        D_00BB63D4->f18 = (P_00824EA0 *)(local_10c->f04 - local_8g->f04);
        func_006635F2(D_00BB63D4, (P_00A21A58 *)((int)D_00BB63D4 + 16), (S_00660C64_8 *)((int)D_00BB63D4 + 32));
        D_00BB63D8[arg1].f08 = -(int)D_00BB63D4->f20 * 96 >> 12;
        D_00BB63D8[arg1].f0A = -D_00BB63D4->f24 * 96 >> 12;
        D_00BB63D8[arg1].f0C = -D_00BB63D4->f28 * 96 >> 12;
        D_00BB63D8[arg1].f14 = 0;
        D_00BB63D8[arg1].f12 = 0;
        D_00BB63D8[arg1].f10 = 0;
        D_00BB63D8[arg1].f18 = rand() % 256 - 128;
        D_00BB63D8[arg1].f1A = rand() % 256 - 128;
        D_00BB63D8[arg1].f1C = rand() % 256 - 128;
        arg1++;
        *(int *)&local_1Cl += 20;
    }
    return arg1;
}

/* @draft 0x00591745 ff7 func_00591745 */
void func_00591745(void)
{
    int unused_1Cf[3];
    int local_10d;
    S_00591745_mC *local_Cf;
    int unused_8m;
    int local_4i;

    local_Cf = (S_00591745_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BAF8C4 & 1)) {
        D_00BAF8C4 |= 1;
        D_00BAF8C0 = (P_00BAF8C0 *)func_00660AC0(0);
    }
    D_008AE538 = (int *)D_008AE250[local_Cf->f00];
    D_008AE528 = func_00688905(D_008AA580[local_Cf->f00], D_00BBCFB8);
    local_4i = local_Cf->f02;
    if (local_4i < 25) {
        D_008AE532 = 0;
        D_008AE542 = 0;
        if (local_4i < 5) {
            local_10d = (local_4i << 12) / 5;
            D_00BAF8C0->f10 = local_10d * 0x1200 >> 12;
            D_00BAF8C0->f0C = D_00BAF8C0->f10;
            D_00BAF8C0->f08 = D_00BAF8C0->f0C;
        } else {
            D_00BAF8C0->f10 = 0x1200;
            D_00BAF8C0->f0C = 0x1200;
            D_00BAF8C0->f08 = 0x1200;
        }
        func_00661945((S_005D2B8F_C *)D_00BB4978, (char *)local_Cf->f14, (S_00660E0B_8 *)((int)D_00BAF8C0 + 24));
        func_00662E50((S_005D2B8F_C *)((int)D_00BAF8C0 + 24), (P_00A97BB4 *)((int)D_00BAF8C0 + 8));
        func_00663133((S_00663133_8 *)((int)D_00BAF8C0 + 24));
        func_006631C7((S_00660E0B_8 *)((int)D_00BAF8C0 + 24));
        D_00BB50F4 = func_005D1B14((S_005D1B14_8 *)&D_008AE528, D_00BD27D8 + 112, 12, D_00BB50F4);
    } else {
        local_4i -= 25;
        if (local_4i < 30) {
            local_10d = (local_4i << 12) / 30;
            if (!local_4i) {
                D_00BAF8C0->f10 = 0x1200;
                D_00BAF8C0->f0C = 0x1200;
                D_00BAF8C0->f08 = 0x1200;
                func_00662E50(local_Cf->f14, (P_00A97BB4 *)((int)D_00BAF8C0 + 8));
            }
            func_00662598((P_009E5084 *)((int)local_Cf + 4), (S_005D2B8F_C *)((int)D_00BAF8C0 + 24));
            if (!D_00DB2454) {
                local_Cf->f04 += local_Cf->f0C;
                local_Cf->f06 += local_Cf->f0E;
                local_Cf->f08 += local_Cf->f10;
            }
            func_00661945((S_005D2B8F_C *)D_00BB4978, (char *)local_Cf->f14, (S_00660E0B_8 *)((int)D_00BAF8C0 + 54));
            func_00591E14((int *)D_008AE250[local_Cf->f00], local_Cf->f1A, (S_005D2B8F_C *)((int)D_00BAF8C0 + 24), (S_005D2B8F_C *)((int)D_00BAF8C0 + 54));
            func_00662E1F(0, 0, 0);
            D_008AE532 = local_10d;
            D_008AE542 = local_10d;
            func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(12, D_00BBCFB8));
            func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(13, D_00BBCFB8));
            D_00BB50F4 = func_00591ABD((S_00591ABD_8 *)&D_008AE538, D_00BD27D8 + 112, 12, (int)D_00BB50F4, (S_00663133_8 *)(local_Cf->f1A * 30 + (int)D_00BB00A0));
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x00591ABD ff7 func_00591ABD */
S_0044246C_m50 *func_00591ABD(S_00591ABD_8 *arg0, int arg1, int arg2, int arg3, S_00663133_8 *arg4)
{
    int local_3Cn[2];
    S_00591ABD_m34 *local_34h;
    int local_30i;
    S_00591ABD_m2C *local_2Cj;
    int local_28[3];
    int local_1Ch;
    S_00591ABD_m18 *local_18c;
    int local_14p;
    int unused_10k;
    S_00591ABD_mC *local_Cj;
    int unused_8k;
    S_00591ABD_m4 *local_4i;

    if (!(D_00BBB104 & 1)) {
        D_00BBB104 |= 1;
        D_00BBB0D8 = (P_00A9D7E0 *)func_00660AC0(192);
    }
    local_14p = (int)arg0->f00 + 4;
    local_2Cj = (S_00591ABD_m2C *)(local_14p + *arg0->f00);
    local_34h = (S_00591ABD_m34 *)func_00666D07();
    local_1Ch = local_2Cj->f00;
    *(int *)&local_2Cj += 4;
    local_4i = (S_00591ABD_m4 *)(local_14p + local_2Cj->f00);
    local_Cj = (S_00591ABD_mC *)(local_14p + local_2Cj->f02);
    local_18c = (S_00591ABD_m18 *)(local_14p + local_2Cj->f04);
    for (local_30i = 0; local_30i < local_1Ch; local_30i++) {
        D_00BBB0D8->f20 = (local_4i->f00 + local_Cj->f00 + local_18c->f00) / 3;
        D_00BBB0D8->f22 = (local_4i->f02 + local_Cj->f02 + local_18c->f02) / 3;
        D_00BBB0D8->f24 = (local_4i->f04 + local_Cj->f04 + local_18c->f04) / 3;
        D_00BBB0D8->f00 = local_4i->f00 - D_00BBB0D8->f20;
        D_00BBB0D8->f02 = local_4i->f02 - D_00BBB0D8->f22;
        D_00BBB0D8->f04 = local_4i->f04 - D_00BBB0D8->f24;
        D_00BBB0D8->f08 = local_Cj->f00 - D_00BBB0D8->f20;
        D_00BBB0D8->f0A = local_Cj->f02 - D_00BBB0D8->f22;
        D_00BBB0D8->f0C = local_Cj->f04 - D_00BBB0D8->f24;
        D_00BBB0D8->f10 = local_18c->f00 - D_00BBB0D8->f20;
        D_00BBB0D8->f12 = local_18c->f02 - D_00BBB0D8->f22;
        D_00BBB0D8->f14 = local_18c->f04 - D_00BBB0D8->f24;
        func_00663133(arg4);
        func_006631C7((S_00660E0B_8 *)arg4);
        *(int *)&arg4 += 30;
        func_00666D40();
        func_0066749B(D_00BBB0D8, (P_00A488B4 *)((int)D_00BBB0D8 + 8), (P_00A488B4 *)((int)D_00BBB0D8 + 16));
        func_006674CD();
        local_4i = (S_00591ABD_m4 *)(local_14p + local_2Cj->f14);
        local_Cj = (S_00591ABD_mC *)(local_14p + local_2Cj->f16);
        local_18c = (S_00591ABD_m18 *)(local_14p + local_2Cj->f18);
        func_0066750E((int *)(int)local_28);
        if (!(local_28[0] & 0x60000)) {
            local_34h->f00 = 0x7000000;
            func_0066752E((int *)(int)local_3Cn);
            local_34h->f16 = local_2Cj->f06 | 0x20;
            func_0066BCF7((S_0066BCF7_8 *)((int)local_2Cj + 16), arg0->f0A, (P_00A76A28 *)((int)local_34h + 4));
            local_34h->f07 = 38;
            local_34h->f0C = local_2Cj->f0C;
            local_34h->f14 = local_2Cj->f10;
            local_34h->f1C = local_2Cj->f12;
            func_00669EEE((S_00669EEE_m64 *)local_34h);
        }
        *(int *)&local_2Cj += 20;
    }
    return (S_0044246C_m50 *)local_34h;
}

/* @draft 0x00591E14 ff7 func_00591E14 */
void func_00591E14(int *arg0, int arg1, S_005D2B8F_C *arg2, S_005D2B8F_C *arg3)
{
    int local_10i;
    s16 *local_Cd;
    int local_8e;
    int local_4i;

    if (!(D_00BBC8A4 & 1)) {
        D_00BBC8A4 |= 1;
        D_00BB50F0 = func_00660AC0(192);
    }
    local_4i = (int)arg0 + 4;
    local_Cd = (s16 *)(local_4i + *arg0);
    local_8e = *local_Cd;
    for (local_10i = arg1; local_10i < arg1 + local_8e; local_10i++) {
        if (!D_00DB2454) {
            D_00BB63D8[local_10i].f00 += D_00BB63D8[local_10i].f08;
            D_00BB63D8[local_10i].f02 += D_00BB63D8[local_10i].f0A;
            D_00BB63D8[local_10i].f04 += D_00BB63D8[local_10i].f0C;
            D_00BB63D8[local_10i].f08 = D_00BB63D8[local_10i].f08 * 0xe00 >> 12;
            D_00BB63D8[local_10i].f0A = D_00BB63D8[local_10i].f0A * 0xe00 >> 12;
            D_00BB63D8[local_10i].f0C = D_00BB63D8[local_10i].f0C * 0xe00 >> 12;
        }
        arg2->f12 = D_00BB63D8[local_10i].f00;
        arg2->f16 = D_00BB63D8[local_10i].f02;
        arg2->f1A = D_00BB63D8[local_10i].f04;
        func_00661945(arg3, (char *)arg2, (S_00660E0B_8 *)(local_10i * 30 + (int)D_00BB00A0));
    }
}

/* @draft 0x00591FD3 ff7 func_00591FD3 */
void func_00591FD3(void)
{
    int local_10i;
    S_00591FD3_mC *local_Cd;
    int local_8e;
    S_00591FD3_m4 *local_4i;

    local_4i = (S_00591FD3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BB4968 & 1)) {
        D_00BB4968 |= 1;
        D_00BB48D0 = (P_00A76A1C *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    for (local_8e = 0; local_8e < 4; local_8e++) {
        local_Cd = (S_00591FD3_mC *)(func_005BEBC0((int)func_005921E1) * 32 + (int)&D_00BECDC8[0].f00);
        D_00BB48D0->f00 = D_008AE508[local_8e].f00 + rand() % 0x640 + (-800);
        D_00BB48D0->f02 = 0;
        D_00BB48D0->f04 = D_008AE508[local_8e].f04 + rand() % 0x640 + (-800);
        func_005D2B8F(D_00BB48D0, (S_005D2B8F_C *)(D_00BBCFD0 * 30 + (int)D_00BBC8A8));
        func_00662598((P_009E5084 *)D_008AE558, (S_005D2B8F_C *)((int)D_00BB48D0 + 8));
        func_006619F6((S_00663133_8 *)(D_00BBCFD0 * 30 + (int)D_00BBC8A8), (S_005D2B8F_C *)((int)D_00BB48D0 + 8));
        D_00BBC8BA[D_00BBCFD0].f00 = D_00BB48D0->f00;
        D_00BBC8BA[D_00BBCFD0].f04 = D_00BB48D0->f02;
        D_00BBC8BA[D_00BBCFD0].f08 = D_00BB48D0->f04;
        local_Cd->f14 = D_00BBCFD0 * 30 + (int)D_00BBC8A8;
        if (0) {
            local_10i = 0x6000;
        } else {
            local_10i = rand() % 0x2000 + 0x4000;
        }
        local_Cd->f18 = local_10i;
        D_00BBCFD0++;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 15) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005921E1 ff7 func_005921E1 */
void func_005921E1(void)
{
    S_005921E1_m4 *local_4i;

    local_4i = (S_005921E1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BB50FC & 1)) {
        D_00BB50FC |= 1;
        D_00BB4998 = func_00660AC0(0);
    }
    D_008AE548 = func_00688985(10, D_00BBCFB8);
    D_008AE54C = func_00688945(10, D_00BBCFB8);
    func_00661945((S_005D2B8F_C *)D_00BB4978, (char *)local_4i->f14, (S_00660E0B_8 *)((int)D_00BB4998 + 16));
    func_005D2C8B((S_005D2C8B_8 *)((int)D_00BB4998 + 16));
    D_00BB4998->f08 = local_4i->f18;
    D_00BB4998->f04 = D_00BB4998->f08;
    D_00BB4998->f00 = D_00BB4998->f04;
    func_00662E50((S_005D2B8F_C *)((int)D_00BB4998 + 16), (P_00A97BB4 *)D_00BB4998);
    func_00663133((S_00663133_8 *)((int)D_00BB4998 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00BB4998 + 16));
    D_008AE554 = local_4i->f02;
    D_00BB50F4 = func_005D1F6B((S_005D1F6B_8 *)&D_008AE548, D_00BD27D8 + 112, 12, D_00BB50F4);
    if (!D_00DB2454 && D_008AE548) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008AE548->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00592364 ff7 func_00592364 */
void func_00592364(void)
{
    int local_8a;
    S_00592364_m4 *local_4i;

    local_4i = (S_00592364_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = (int)D_00BD78EC;
    if (!(D_00BB50EC & 1)) {
        D_00BB50EC |= 1;
        D_00BB499C = (P_00BB499C *)func_00660AC0(0);
    }
    func_00429328(3, 48, (S_00663133_8 *)(local_8a + 0xb34));
    func_005D29A0((S_005D29A0_8 *)D_00BB4978, (S_00663133_8 *)(local_8a + 0xb34), (S_00663133_8 *)D_00BB499C);
    D_00BAF8BC->f18 = D_00BB499C->f12;
    D_00BAF8BC->f04 = D_00BAF8BC->f18;
    D_00BAF8BC->f1A = D_00BB499C->f16;
    D_00BAF8BC->f06 = D_00BAF8BC->f1A;
    D_00BAF8BC->f1C = D_00BB499C->f1A;
    D_00BAF8BC->f08 = D_00BAF8BC->f1C;
    func_006617FF((S_005D2B8F_C *)D_00BB499C, (P_009E5084 *)D_008AE560, (P_00BADF18 *)((int)D_00BAF8BC + 32));
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005924A8 ff7 func_005924A8 */
void func_005924A8(void)
{
    S_005924A8_m18 *local_18;
    int local_14g;
    int unused_10o;
    S_004FAA1C_m14 *local_Cg;
    S_005924A8_m8 *local_8g;
    int local_4i;

    local_8g = (S_005924A8_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18 = (S_005924A8_m18 *)D_00BD78EC;
    if (!(D_00BB49D0 & 1)) {
        D_00BB49D0 |= 1;
        D_00BAF8B8 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8g->f02;
        if (local_4i < 34) {
        } else {
            local_4i -= 34;
            if (local_4i < 75) {
                if (!local_4i) {
                    local_Cg = func_005BFA10(1);
                    func_006617FF((S_005D2B8F_C *)D_00BBB0E0, (P_009E5084 *)&D_008AE260, D_00BAF8B8);
                    local_Cg->f04 = D_00BAF8B8->f00 + D_00BBB0F2;
                    local_Cg->f06 = D_00BAF8B8->f02 + D_00BBB0F6;
                    local_Cg->f08 = D_00BAF8B8->f04 + D_00BBB0FA;
                    local_Cg->f10 = D_00BBCFC2 + 0x800;
                    local_18->f06 = 0x1800;
                }
                local_14g = (local_4i << 12) / 75;
                D_008AE262 = (local_14g * 0x7d0 >> 12) - 0xbb8;
            } else {
                local_4i -= 75;
                if (local_4i < 90 && local_4i == 89) {
                    func_005BFA10(2);
                    local_8g->f00 = 0xffff;
                }
            }
        }
        func_006617FF((S_005D2B8F_C *)D_00BBB0E0, (P_009E5084 *)&D_008AE260, D_00BAF8B8);
        local_18->f166 = D_00BAF8B8->f00 + D_00BBB0F2;
        local_18->f168 = D_00BAF8B8->f02 + D_00BBB0F6;
        local_18->f16A = D_00BAF8B8->f04 + D_00BBB0FA;
        local_8g->f02++;
    }
}
