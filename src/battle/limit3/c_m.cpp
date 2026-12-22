#include "game.h"

/* @draft 0x004C4B50 ff7 func_004C4B50 */
void func_004C4B50(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AF50D0) {
        local_E4o = 32;
        local_4i = (S_00428FFC_mC *)D_008223B0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/C_M", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AF50D0, local_18e);
    }
}

/* @draft 0x004C4BE0 ff7 func_004C4BE0 */
int func_004C4BE0(int arg0, int arg1)
{
    func_004C4B50();
    D_00AF50C4 = 8;
    D_00AF50B0 = 0;
    D_00AF50C8 = 240;
    D_00AF50CC = 240;
    D_00AF50C0 = 240;
    D_00AF50A0 = 0x400;
    D_00AF50BC = 0x400;
    func_004C4C3B(arg0, arg1);
    return 0;
}

/* @draft 0x004C4C3B ff7 func_004C4C3B */
void func_004C4C3B(int arg0, int arg1)
{
    s16 local_Cb[2];
    s16 local_8;
    S_004C4C3B_m4 *local_4i;

    D_00AF50B8 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00AF50A8);
    local_4i = (S_004C4C3B_m4 *)(func_005BEBC0((int)func_004C4D8D) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f35, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f06 -= 1000;
    local_Cb[0] = D_00AF50A8 - local_4i->f04;
    local_Cb[1] = 0;
    local_8 = D_00AF50AC - local_4i->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_Cb, (S_005D2B8F_C *)D_00AF5080);
    local_4i->f1E = arg1;
    func_004C4B50();
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 16);
    func_00736F40(40, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 296, 0, 0, 0, 0, 0, 0);
    func_00736F40(41, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 426, 0, 0, 0, 0, 0, 0);
    D_00BEC99C = 1;
}

/* @draft 0x004C4D8D ff7 func_004C4D8D */
void func_004C4D8D(void)
{
    int unused_48c[13];
    S_004C4D8D_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    int unused_8n;
    S_004C4D8D_m4 *local_4i;

    local_4i = (S_004C4D8D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 20) {
            local_14g = (S_004C4D8D_m14 *)(func_005BEBC0((int)func_004C647A) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
        }
        if (local_4i->f02 == 20) {
            local_14g = (S_004C4D8D_m14 *)(func_005BEBC0((int)func_004C5C4E) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
        }
        if (local_4i->f02 == 50) {
            local_14g = (S_004C4D8D_m14 *)(func_005BEBC0((int)func_004C624C) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
        }
        if (local_4i->f02 == 135) {
            local_14g = (S_004C4D8D_m14 *)(func_005BEBC0((int)func_004C5200) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
        }
        if (local_4i->f02 >= 170 && (local_4i->f02 < 200 && !(local_4i->f02 % 5))) {
            local_14g = (S_004C4D8D_m14 *)(func_005BEBC0((int)func_004C5346) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = D_00AF50A8;
            local_14g->f06 = D_00AF50AA;
            local_14g->f08 = D_00AF50AC;
        }
        if (local_4i->f02 == 140) {
            local_14g = (S_004C4D8D_m14 *)(func_005BEBC0((int)func_004C5477) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
            func_00736F40(40, func_005C0035((P_009E5084 *)((int)local_14g + 4)), 386, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 == 170) {
            func_005BEBC0((int)func_004C5151);
        }
        if (local_4i->f02 == 170) {
            local_14g = (S_004C4D8D_m14 *)(func_005BEBC0((int)func_004C566F) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = D_00AF50A8;
            local_14g->f06 = D_00AF50AA;
            local_14g->f08 = D_00AF50AC;
            func_00736F40(40, func_005C0035((P_009E5084 *)((int)local_14g + 4)), 525, 0, 0, 0, 0, 0, 0);
            func_00736F40(41, func_005C0035((P_009E5084 *)((int)local_14g + 4)), 602, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 == 230) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                if (D_00AF50B8 & 1 << local_Cg) {
                    func_005C00C8(local_Cg);
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 250) {
            func_005BFBD5(0, 12);
            D_00BEC99C = 0;
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C5151 ff7 func_004C5151 */
void func_004C5151(void)
{
    S_004C5151_m4 *local_4i;

    local_4i = (S_004C5151_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00AF50C8, D_00AF50CC, D_00AF50C0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 24) {
            D_00AF50CC -= 10;
            D_00AF50C0 -= 10;
        }
        D_00AF50C8 -= 4;
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C5200 ff7 func_004C5200 */
void func_004C5200(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004C5200_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004C5200_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00822668 = func_00688905(4, D_00AF50D0);
    func_00662598((P_009E5084 *)D_00822660, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00AF5080, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f02 * 0x5dc;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_00822672 = local_34e->f02 * 256;
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_00822668, D_00BD27D8 + 112, 12, D_00AF50B4);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 30) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C5346 ff7 func_004C5346 */
void func_004C5346(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004C5346_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004C5346_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00822678 = func_00688905(14, D_00AF50D0);
    func_00662598((P_009E5084 *)D_00AF50D8, (S_005D2B8F_C *)(int)local_54j);
    local_8h = local_34e->f02 * 0x7d0;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_00822682 = local_34e->f02 * 256;
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_00822678, D_00BD27D8 + 112, 12, D_00AF50B4);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 30) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C5477 ff7 func_004C5477 */
void func_004C5477(void)
{
    int local_78h[4];
    int local_68j[2];
    int local_60g[2];
    int unused_58b;
    int local_54e;
    int local_50f;
    int local_4Cf;
    int local_48d;
    int local_44d;
    int local_40b;
    int local_3Cf;
    int local_38;
    S_004C5477_m34 *local_34a;
    int local_30n[8];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_34a = (S_004C5477_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_54e = 6;
    local_50f = 7;
    local_4Cf = 8;
    local_48d = 9;
    local_44d = 10;
    local_40b = 11;
    local_3Cf = 12;
    local_38 = 13;
    func_00662598((P_009E5084 *)D_00822698, (S_005D2B8F_C *)(int)local_78h);
    func_00661AF5((S_005D2B8F_C *)D_00AF5080, (S_005D2B8F_C *)(int)local_78h, (S_00663133_8 *)(int)local_78h);
    local_8i = 0x5000 - local_34a->f02 * 600;
    local_10o = local_8i;
    local_Ck = 0x4000;
    func_00662E50((S_005D2B8F_C *)(int)local_78h, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_68j + 2) = local_34a->f04;
    *(int *)((char *)local_68j + 6) = local_34a->f06;
    *(int *)((char *)local_60g + 2) = local_34a->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78h, (S_00660E0B_8 *)(int)local_30n);
    func_00663133((S_00663133_8 *)(int)local_30n);
    func_006631C7((S_00660E0B_8 *)(int)local_30n);
    func_00662E1F(0, 0, 0);
    D_00822692 = 0x1000 - D_00AF50C4 * 256;
    D_00822688 = func_00688905(5, D_00AF50D0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_00822688, D_00BD27D8 + 112, 12, D_00AF50B4);
    D_00822688 = func_00688905(*(int *)((char *)&local_54e + (local_34a->f02 % 8) * 4), D_00AF50D0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_00822688, D_00BD27D8 + 112, 12, D_00AF50B4);
    if (D_00DB2454) {
    } else {
        if (local_34a->f02 >= 22) {
            D_00AF50C4--;
        }
        local_34a->f02++;
        if (local_34a->f02 == 30) {
            local_34a->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C566F ff7 func_004C566F */
void func_004C566F(void)
{
    int local_84h[4];
    int local_74j[2];
    int local_6Cj[2];
    S_004C566F_m64 *local_64h;
    s16 local_60h;
    int local_5Ch;
    int local_58f;
    int local_54c;
    int local_50c;
    int local_4Cg;
    int local_48a;
    int local_44b;
    int local_40c;
    S_004C566F_m3C *local_3Cc;
    int local_38p[8];
    s16 local_18n;
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_3Cc = (S_004C566F_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_5Ch = 19;
    local_58f = 20;
    local_54c = 21;
    local_50c = 22;
    local_4Cg = 23;
    local_48a = 24;
    local_44b = 25;
    local_40c = 26;
    func_00662598((P_009E5084 *)D_00AF50E0, (S_005D2B8F_C *)(int)local_84h);
    local_8i = local_3Cc->f02 * 400 + 0x1000;
    local_10o = local_8i;
    local_Ck = 0x7f00;
    func_00662E50((S_005D2B8F_C *)(int)local_84h, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_74j + 2) = local_3Cc->f04;
    *(int *)((char *)local_74j + 6) = local_3Cc->f06;
    *(int *)((char *)local_6Cj + 2) = local_3Cc->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_84h, (S_00660E0B_8 *)(int)local_38p);
    func_00663133((S_00663133_8 *)(int)local_38p);
    func_006631C7((S_00660E0B_8 *)(int)local_38p);
    func_00662E1F(0, 0, 0);
    D_008226AA = local_3Cc->f02 * 68;
    D_008226A0 = func_00688905(27, D_00AF50D0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_008226A0, D_00BD27D8 + 112, 12, D_00AF50B4);
    D_008226A0 = func_00688905(*(int *)((char *)&local_5Ch + (local_3Cc->f02 % 8) * 4), D_00AF50D0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_008226A0, D_00BD27D8 + 112, 12, D_00AF50B4);
    if (D_00DB2454) {
    } else {
        local_18n = local_3Cc->f02 * 70 + 400;
        if (local_3Cc->f02 < 50) {
            local_64h = (S_004C566F_m64 *)(func_005BEBC0((int)func_004C5ACB) * 32 + (int)&D_00BECDC8[0].f00);
            local_14n = rand() % 0x1000;
            local_64h->f04 = local_3Cc->f04 + (func_00661FF8(local_14n) * local_18n >> 12);
            local_64h->f08 = local_3Cc->f08 + (func_00661FBD(local_14n) * local_18n >> 12);
            local_64h->f06 = 0;
            local_64h->f16 = rand() % 4;
            local_64h->f14 = rand() % 0x1000;
        }
        for (local_60h = 0; local_60h < 4; local_60h++) {
            local_64h = (S_004C566F_m64 *)(func_005BED02((int)func_004C59FA) * 32 + (int)&D_00BEDA50[0].f00);
            local_14n = rand() % 0x1000;
            local_64h->f04 = local_3Cc->f04 + (func_00661FF8(local_14n) * local_18n >> 12);
            local_64h->f08 = local_3Cc->f08 + (func_00661FBD(local_14n) * local_18n >> 12);
            local_64h->f06 = 0;
        }
        D_00BEC852 += 64 - local_3Cc->f02 % 2 * 128;
        local_3Cc->f02++;
        if (local_3Cc->f02 == 60) {
            local_3Cc->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C59FA ff7 func_004C59FA */
void func_004C59FA(void)
{
    S_004C59FA_m4 *local_4i;

    local_4i = (S_004C59FA_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00822630 = func_00688985(31, D_00AF50D0);
    D_00822634 = func_00688945(31, D_00AF50D0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, 0);
    D_0082263C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00822630, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_00822630) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00822630->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C5ACB ff7 func_004C5ACB */
void func_004C5ACB(void)
{
    s16 local_6C[2];
    s16 local_68g;
    int local_64h[4];
    int local_54e[2];
    int local_4Ci[2];
    int local_44c;
    int local_40e;
    int local_3Ce;
    int local_38b;
    S_004C5ACB_m34 *local_34p;
    int local_30a[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34p = (S_004C5ACB_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44c = 15;
    local_40e = 16;
    local_3Ce = 17;
    local_38b = 18;
    local_8h = local_34p->f16 < 2 ? 0x800 : 0x2000;
    local_Cj = local_8h;
    local_10n = local_Cj;
    local_6C[1] = 0;
    local_6C[0] = local_6C[1];
    local_68g = local_34p->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_6C, (S_00663133_8 *)(int)local_64h);
    func_00662E50((S_005D2B8F_C *)(int)local_64h, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_54e + 2) = local_34p->f04;
    *(int *)((char *)local_54e + 6) = local_34p->f06;
    *(int *)((char *)local_4Ci + 2) = local_34p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64h, (S_00660E0B_8 *)(int)local_30a);
    func_00663133((S_00663133_8 *)(int)local_30a);
    func_006631C7((S_00660E0B_8 *)(int)local_30a);
    D_00822650 = func_00688905(*(int *)((char *)&local_44c + local_34p->f16 * 4), D_00AF50D0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_00822650, D_00BD27D8 + 112, 12, D_00AF50B4);
    if (D_00DB2454) {
    } else {
        local_34p->f06 -= 400;
        local_34p->f14 += 256;
        local_34p->f02++;
        if (local_34p->f02 == 10) {
            local_34p->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C5C4E ff7 func_004C5C4E */
void func_004C5C4E(void)
{
    int local_6C;
    s16 local_68g[2];
    s16 local_64h;
    int local_60e[4];
    int local_50f[2];
    int local_48c[2];
    S_004C5C4E_m40 *local_40e;
    s16 local_3Ce[2];
    s16 local_38b;
    S_004C5C4E_m34 *local_34p;
    int local_30a[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34p = (S_004C5C4E_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008226E8 = func_00688985(30, D_00AF50D0);
    D_008226EC = func_00688945(30, D_00AF50D0);
    local_8h = D_00AF50BC;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662598((P_009E5084 *)D_00AF50E8, (S_005D2B8F_C *)(int)local_60e);
    func_00662E50((S_005D2B8F_C *)(int)local_60e, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_50f + 2) = local_34p->f04;
    *(int *)((char *)local_50f + 6) = local_34p->f06;
    *(int *)((char *)local_48c + 2) = local_34p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_60e, (S_00660E0B_8 *)(int)local_30a);
    func_00663133((S_00663133_8 *)(int)local_30a);
    func_006631C7((S_00660E0B_8 *)(int)local_30a);
    func_00662E1F(0, 0, 0);
    D_008226D8 = func_00688905(1, D_00AF50D0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_008226D8, D_00BD27D8 + 112, 12, D_00AF50B4);
    D_008226D8 = func_00688905(2, D_00AF50D0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_008226D8, D_00BD27D8 + 112, 12, D_00AF50B4);
    func_005D2AB4((P_009E5084 *)((int)local_34p + 4), D_00AF50BC, 0);
    D_008226F4 = local_34p->f02 % 2;
    D_00AF50B4 = func_005D1F6B((S_005D1F6B_8 *)&D_008226E8, D_00BD27D8 + 112, 12, D_00AF50B4);
    if (D_00DB2454) {
    } else {
        if (local_34p->f02 >= 20 && local_34p->f02 < 110) {
            local_40e = (S_004C5C4E_m40 *)(func_005BEBC0((int)func_004C5FA6) * 32 + (int)&D_00BECDC8[0].f00);
            local_68g[0] = 0;
            local_68g[1] = 0;
            local_64h = 0xfa0;
            local_3Ce[0] = rand() % 0x1000;
            local_3Ce[1] = rand() % 0x1000;
            local_38b = 0;
            func_00662598((P_009E5084 *)(int)local_3Ce, (S_005D2B8F_C *)(int)local_60e);
            *(int *)((char *)local_48c + 2) = 0;
            *(int *)((char *)local_50f + 6) = *(int *)((char *)local_48c + 2);
            *(int *)((char *)local_50f + 2) = *(int *)((char *)local_50f + 6);
            func_00663133((S_00663133_8 *)(int)local_60e);
            func_006631C7((S_00660E0B_8 *)(int)local_60e);
            func_00662A63((P_009E5084 *)(int)local_68g, (S_00662A63_C *)(int)local_68g, (int *)(int)&local_6C);
            local_40e->f04 = local_34p->f04 + local_68g[0];
            local_40e->f06 = local_34p->f06 + local_68g[1];
            local_40e->f08 = local_34p->f08 + local_64h;
            local_40e->f0C = -local_68g[0] / 10;
            local_40e->f0E = -local_68g[1] / 10;
            local_40e->f10 = -local_64h / 10;
        }
        if (local_34p->f02 < 120) {
            D_00AF50BC += 64;
        } else {
            D_00AF50BC -= 256;
        }
        local_34p->f02++;
        if (local_34p->f02 == 150) {
            local_34p->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C5FA6 ff7 func_004C5FA6 */
void func_004C5FA6(void)
{
    int unused_6Cg;
    int local_68h[4];
    int local_58f[2];
    int local_50d[2];
    S_004C5FA6_m48 *local_48b;
    S_004C5FA6_m44 *local_44p;
    int local_40o[8];
    int local_20m[8];

    local_44p = (S_004C5FA6_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008226B0 = func_00688905(3, D_00AF50D0);
    func_005D2B8F((P_00A76A1C *)((int)local_44p + 12), (S_005D2B8F_C *)(int)local_40o);
    func_00662598((P_009E5084 *)D_008226D0, (S_005D2B8F_C *)(int)local_68h);
    func_00661AF5((S_005D2B8F_C *)(int)local_40o, (S_005D2B8F_C *)(int)local_68h, (S_00663133_8 *)(int)local_68h);
    func_00662E50((S_005D2B8F_C *)(int)local_68h, (P_00A97BB4 *)D_008226C0);
    *(int *)((char *)local_58f + 2) = local_44p->f04;
    *(int *)((char *)local_58f + 6) = local_44p->f06;
    *(int *)((char *)local_50d + 2) = local_44p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68h, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_008226B0, D_00BD27D8 + 112, 12, D_00AF50B4);
    if (D_00DB2454) {
    } else {
        local_44p->f04 += local_44p->f0C;
        local_44p->f06 += local_44p->f0E;
        local_44p->f08 += local_44p->f10;
        local_44p->f02++;
        if (local_44p->f02 == 9) {
            local_48b = (S_004C5FA6_m48 *)(func_005BED02((int)func_004C6159) * 32 + (int)&D_00BEDA50[0].f00);
            local_48b->f04 = local_44p->f04;
            local_48b->f06 = local_44p->f06;
            local_48b->f08 = local_44p->f08;
            local_44p->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C6159 ff7 func_004C6159 */
void func_004C6159(void)
{
    S_004C6159_m4 *local_4i;

    local_4i = (S_004C6159_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00822640 = func_00688985(29, D_00AF50D0);
    D_00822644 = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0082264C = local_4i->f02 ? 1 : 0;
    D_0082264A = 128 - local_4i->f02 * 16;
    D_00822649 = D_0082264A;
    D_00822648 = D_00822649;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00822640, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C624C ff7 func_004C624C */
void func_004C624C(void)
{
    int local_74i;
    s16 local_70j[2];
    s16 local_6Cj;
    s16 local_68h[2];
    s16 local_64e;
    int local_60f[4];
    int local_50c[2];
    int local_48d[2];
    s16 local_40b;
    s16 local_3Cf;
    s16 local_38;
    S_004C624C_m34 *local_34a;
    int unused_30j[8];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_34a = (S_004C624C_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008226F8 = func_00688985(28, D_00AF50D0);
    D_008226FC = func_00688945(28, D_00AF50D0);
    local_8i = D_00AF50A0;
    local_Ck = local_8i;
    local_10o = local_Ck;
    local_38 = local_34a->f02 * 128;
    for (local_3Cf = 0; local_3Cf < 3; local_3Cf++) {
        for (local_40b = 0; local_40b < 16; local_40b++) {
            local_68h[0] = func_00661FBD(local_40b * 256 + local_38) * 600 >> 12;
            local_68h[1] = func_00661FF8(local_40b * 256 + local_38) * 600 >> 12;
            local_64e = 0;
            local_70j[0] = local_34a->f02 * 64;
            local_70j[1] = local_3Cf * 0x555;
            local_6Cj = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_70j, (S_00663133_8 *)(int)local_60f);
            func_00662E50((S_005D2B8F_C *)(int)local_60f, (P_00A97BB4 *)(int)&local_10o);
            *(int *)((char *)local_50c + 2) = local_34a->f04;
            *(int *)((char *)local_50c + 6) = local_34a->f06;
            *(int *)((char *)local_48d + 2) = local_34a->f08;
            func_00663133((S_00663133_8 *)(int)local_60f);
            func_006631C7((S_00660E0B_8 *)(int)local_60f);
            func_00662A63((P_009E5084 *)(int)local_68h, (S_00662A63_C *)(int)local_68h, (int *)(int)&local_74i);
            func_005D2AB4((P_009E5084 *)(int)local_68h, 0x1000, 0);
            D_00AF50B4 = func_005D1F6B((S_005D1F6B_8 *)&D_008226F8, D_00BD27D8 + 112, 12, D_00AF50B4);
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_34a->f02 < 40) {
            D_00AF50A0 += 128;
        } else {
            D_00AF50A0 -= 72;
        }
        local_34a->f02++;
        if (local_34a->f02 == 120) {
            local_34a->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C647A ff7 func_004C647A */
void func_004C647A(void)
{
    int local_98h;
    s16 local_94i[2];
    s16 local_90f;
    s16 local_8Cj[2];
    s16 local_88d;
    int local_84e[4];
    int local_74[2];
    int local_6Cg[2];
    int unused_64n;
    s16 local_60a;
    int unused_5Co[2];
    S_004C647A_m54 *local_54o;
    int local_50p[8];
    int local_30n[8];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_54o = (S_004C647A_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00822708 = func_00688905(0, D_00AF50D0);
    D_00822718 = func_00688985(28, D_00AF50D0);
    D_0082271C = func_00688945(28, D_00AF50D0);
    func_00662E1F(0, 0, 0);
    D_00822712 = 0x1000 - D_00AF50B0 * 256;
    for (local_60a = 0; local_60a < 3; local_60a++) {
        local_8i = 0x1000 - local_54o->f02 * 40;
        local_Ck = local_8i;
        local_10o = local_Ck;
        local_8Cj[0] = 0;
        local_8Cj[1] = 0;
        local_88d = (local_60a - 1) * 800;
        local_90f = 0;
        local_94i[1] = local_54o->f02 * 16 + 0x400;
        local_94i[0] = local_54o->f02 * 16;
        func_00662598((P_009E5084 *)(int)local_94i, (S_005D2B8F_C *)(int)local_84e);
        func_00662E50((S_005D2B8F_C *)(int)local_84e, (P_00A97BB4 *)(int)&local_10o);
        *(int *)((char *)local_74 + 2) = local_54o->f04;
        *(int *)((char *)local_74 + 6) = local_54o->f06;
        *(int *)((char *)local_6Cg + 2) = local_54o->f08;
        func_00663133((S_00663133_8 *)(int)local_84e);
        func_006631C7((S_00660E0B_8 *)(int)local_84e);
        func_00662A63((P_009E5084 *)(int)local_8Cj, (S_00662A63_C *)(int)local_8Cj, (int *)(int)&local_98h);
        D_0082272A = local_54o->f02 * ((local_60a + 1) * 16 + 32);
        func_0066239E((P_00B3F1F0 *)D_00822728, (S_00663133_8 *)(int)local_50p);
        local_90f = 0;
        local_94i[1] = local_54o->f02 * 16 + 0x400;
        local_94i[0] = local_54o->f02 * 16;
        func_00662598((P_009E5084 *)(int)local_94i, (S_005D2B8F_C *)(int)local_84e);
        func_00661AF5((S_005D2B8F_C *)(int)local_84e, (S_005D2B8F_C *)(int)local_50p, (S_00663133_8 *)(int)local_84e);
        local_8i = 0x7f00 - local_54o->f02 * 270;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_84e, (P_00A97BB4 *)(int)&local_10o);
        if (local_60a != 1) {
            func_00662E50((S_005D2B8F_C *)(int)local_84e, (P_00A97BB4 *)D_00822730);
        }
        *(int *)((char *)local_74 + 2) = local_8Cj[0];
        *(int *)((char *)local_74 + 6) = local_8Cj[1];
        *(int *)((char *)local_6Cg + 2) = local_88d;
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_84e, (S_00660E0B_8 *)(int)local_30n);
        func_00663133((S_00663133_8 *)(int)local_30n);
        func_006631C7((S_00660E0B_8 *)(int)local_30n);
        D_00AF50B4 = func_005D1B14((S_005D1B14_8 *)&D_00822708, D_00BD27D8 + 112, 12, D_00AF50B4);
    }
    if (D_00DB2454) {
    } else {
        if (local_54o->f02 < 16) {
            D_00AF50B0++;
        }
        local_54o->f02++;
        if (local_54o->f02 == 120) {
            local_54o->f00 = 0xffff;
        }
    }
}
