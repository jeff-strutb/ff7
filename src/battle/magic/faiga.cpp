#include "game.h"

/* @draft 0x0057E1D0 ff7 func_0057E1D0 */
void func_0057E1D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA1EC8) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008A5FB8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/faiga", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA1EC8, local_18e);
    }
}

/* @draft 0x0057E260 ff7 func_0057E260 */
void func_0057E260(int arg0, int arg1)
{
    func_0057E1D0();
    func_0057E27A(arg0, arg1);
}

/* @draft 0x0057E27A ff7 func_0057E27A */
void func_0057E27A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_0057E2CE);
    D_00BA1EC4 = arg0;
    func_005BFF63(32, func_005C00A2(arg0), 142);
}

/* @draft 0x0057E2CE ff7 func_0057E2CE */
void func_0057E2CE(void)
{
    S_0057E2CE_m1C *local_1Ck;
    S_0057E2CE_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_8g = 0;
    for (local_10c = 0; local_8g < 10; local_8g++) {
        if (D_00BA1EC4 & 1 << local_8g) {
            local_10c++;
            if (local_10c == 1) {
                local_14d = local_8g;
            }
        }
    }
    local_1Ck = (S_0057E2CE_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ck->f00 = 0xffff;
    local_1Ck = (S_0057E2CE_m1C *)(func_005BEBC0((int)func_0057ED40) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_10c == 1) {
        func_005D2D70(local_14d, D_00BD2828[local_14d].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
        local_4i = D_00BD2828[local_14d].f12 + 256;
        if (local_4i > 0x76c) {
            local_4i = 0x76c;
        }
    } else {
        func_005BFE39(D_00BA1EC4, (S_005BFE39_C *)((int)local_1Ck + 4));
        local_1Ck->f06 = 0xfb00;
        local_4i = 0x600;
    }
    local_Ch = local_4i << 12;
    local_1Ck->f12 = 0x5555;
    local_1Ck->f14 = local_1Ck->f12 / 8;
    local_1Ck->f16 = local_1Ck->f12;
    local_1Ck->f10 = local_4i >> 1;
    local_18f = (S_0057E2CE_m18 *)(func_005BEBC0((int)func_0057E49B) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
    local_18f->f12 = local_4i;
    local_18f = (S_0057E2CE_m18 *)(func_005BEBC0((int)func_0057EF17) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
    local_18f->f12 = local_4i;
    local_18f->f14 = 0;
    local_18f->f16 = 128;
}

/* @draft 0x0057E49B ff7 func_0057E49B */
void func_0057E49B(void)
{
    S_0057E49B_m14 *local_14i;
    S_0057E49B_m10 *local_10d;
    int local_Cf;
    int local_8f;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_0057E49B_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_14i->f02 == 8) {
            local_Cf = local_14i->f12 << 12;
            local_10d = (S_0057E49B_m10 *)(func_005BEBC0((int)func_0057E746) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f0C = 0;
            local_10d->f0E = 0;
            local_10d->f10 = 0xffec;
            *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)local_14i + 4);
            local_10d->f12 = local_Cf / 750 >> 1;
            local_10d->f14 = local_Cf / 750 / 32;
            local_10d = (S_0057E49B_m10 *)(func_005BEBC0((int)func_0057E944) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f0C = 0;
            local_10d->f0E = 0xfc00;
            local_10d->f10 = 0xffde;
            *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)local_14i + 4);
            local_10d->f12 = local_Cf / 620 >> 1;
            local_10d->f14 = local_Cf / 620 / 32;
            local_10d = (S_0057E49B_m10 *)(func_005BEBC0((int)func_0057EB42) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f0C = 0;
            local_10d->f0E = 0xfc00;
            local_10d->f10 = 0xffe6;
            *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)local_14i + 4);
            local_10d->f12 = local_Cf / 600 >> 1;
            local_10d->f14 = local_Cf / 600 / 32;
        }
        if (local_14i->f02 < 8) {
            D_00BF7578 = 32;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            local_4i = local_14i->f02 * 448;
        } else if (local_14i->f02 >= 38) {
            local_4i = 0xe00 - (local_14i->f02 - 38) * 597;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0xe00;
        }
        if (local_14i->f02 == 29) {
            for (local_8f = 0; local_8f < 10; local_8f++) {
                if (D_00BA1EC4 & 1 << local_8f) {
                    func_005C00C8(local_8f);
                }
            }
        }
        if (local_14i->f02 >= 46) {
            local_4i = 0;
            D_00BF7578 = local_4i;
            local_14i->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_14i->f02++;
    }
}

/* @draft 0x0057E746 ff7 func_0057E746 */
void func_0057E746(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_0057E746_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_0057E746_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0C + local_38e->f0E;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f12;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(2, D_00BA1EC8);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_38e->f02 < 13) {
        local_14p->f0A -= (13 - local_38e->f02) * 9;
    } else if (local_38e->f02 >= 20) {
        local_14p->f0A -= (local_38e->f02 - 20) * 14;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 29) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f12 += local_38e->f14;
        if (local_38e->f12 < 0) {
            local_38e->f12 = 0x7000;
        }
        local_38e->f0C += local_38e->f10;
        local_38e->f02++;
    }
}

/* @draft 0x0057E944 ff7 func_0057E944 */
void func_0057E944(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_0057E944_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_0057E944_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0C + local_38e->f0E;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f12;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00BA1EC8);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_38e->f02 < 13) {
        local_14p->f0A -= (13 - local_38e->f02) * 9;
    } else if (local_38e->f02 >= 22) {
        local_14p->f0A -= (local_38e->f02 - 22) * 9;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 35) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f12 += local_38e->f14;
        if (local_38e->f12 < 0) {
            local_38e->f12 = 0x7000;
        }
        local_38e->f0C += local_38e->f10;
        local_38e->f02++;
    }
}

/* @draft 0x0057EB42 ff7 func_0057EB42 */
void func_0057EB42(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_0057EB42_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_0057EB42_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0C + local_38e->f0E;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f12;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00BA1EC8);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_38e->f02 < 13) {
        local_14p->f0A -= (13 - local_38e->f02) * 9;
    } else if (local_38e->f02 >= 23) {
        local_14p->f0A -= (local_38e->f02 - 23) * 9;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 36) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f12 += local_38e->f14;
        if (local_38e->f12 < 0) {
            local_38e->f12 = 0x7000;
        }
        local_38e->f0C += local_38e->f10;
        local_38e->f02++;
    }
}

/* @draft 0x0057ED40 ff7 func_0057ED40 */
void func_0057ED40(void)
{
    S_0057ED40_m4 *local_4i;

    local_4i = (S_0057ED40_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f12, -local_4i->f10);
    D_008A6008 = func_00688985(0, D_00BA1EC8);
    D_008A600C = func_00688945(0, D_00BA1EC8);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A6008, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 12) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        switch (local_4i->f02) {
        case 0:
        case 1:
            local_4i->f12 -= local_4i->f14;
            break;
        case 2:
            func_005BFAB7(1);
            local_4i->f12 -= local_4i->f14;
            break;
        case 3:
            func_005BFBAC(2);
            local_4i->f12 -= local_4i->f14;
            break;
        case 4:
            local_4i->f12 = local_4i->f16;
            break;
        case 5:
            local_4i->f12 -= local_4i->f14;
            break;
        case 6:
            func_005BFAB7(1);
            local_4i->f12 -= local_4i->f14;
            break;
        case 7:
            func_005BFBAC(4);
        case 8:
        case 9:
        case 10:
        case 11:
            local_4i->f12 -= local_4i->f14;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0057EF17 ff7 func_0057EF17 */
void func_0057EF17(void)
{
    S_0057EF17_m1C *local_1Ck;
    S_0057EF17_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_1Ck = (S_0057EF17_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_1Ck->f02 >= 3 && local_1Ck->f02 <= 36) {
            local_8g = local_1Ck->f12;
            local_10c = (local_8g << 12) / 650;
            local_8g += local_8g >> 1;
            local_Ch = local_8g * 2;
            for (local_4i = 0; local_4i < 3; local_4i++) {
                local_18f = (S_0057EF17_m18 *)(func_005BEBC0((int)func_0057F0AB) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f04 += rand() % local_Ch - local_8g;
                local_18f->f06 += rand() % local_Ch - local_8g;
                local_18f->f08 += rand() % local_Ch - local_8g;
                local_14d = local_1Ck->f14 + rand() % 0x1000 + 0x800;
                local_18f->f12 = local_14d * local_10c >> 12;
            }
            local_1Ck->f14 += local_1Ck->f16;
        }
        if (local_1Ck->f02 >= 46) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x0057F0AB ff7 func_0057F0AB */
void func_0057F0AB(void)
{
    S_0057F0AB_m4 *local_4i;

    local_4i = (S_0057F0AB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A6024 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f12, -(local_4i->f12 >> 2));
    D_008A6018 = func_00688985(1, D_00BA1EC8);
    D_008A601C = func_00688945(1, D_00BA1EC8);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A6018, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}
