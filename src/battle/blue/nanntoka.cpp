#include "game.h"

/* @draft 0x005666B0 ff7 func_005666B0 */
void func_005666B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6D598) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_0089ED40;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/nanntoka", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6D598, local_18e);
        func_0073F54D(D_0089ED38);
    }
}

/* @draft 0x00566751 ff7 func_00566751 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00566751(int arg0, int arg1)
{
    memset((char *)&D_00B66790[0].f00, 0, 0x1f40);
    func_00566776(arg0, arg1);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00566776 ff7 func_00566776 */
void func_00566776(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_005666B0();
    func_005BEBC0((int)func_005667E1);
    D_00B6D590 = arg0;
    D_00B66788 = 1;
    D_00B6D594 = D_00B66788;
    func_005BFF63(33, 64, 0);
}

/* @draft 0x005667E1 ff7 func_005667E1 */
void func_005667E1(void)
{
    S_005667E1_m4 *local_4i;

    local_4i = (S_005667E1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_005667E1_m4 *)(func_005BEBC0((int)func_00566DD1) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = 0;
    local_4i = (S_005667E1_m4 *)(func_005BEBC0((int)func_0056847F) * 32 + (int)&D_00BECDC8[0].f00);
    func_0056684E();
    func_00568C6C();
}

/* @draft 0x0056684E ff7 func_0056684E */
void func_0056684E(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_1Ck = 0;
    local_14d = func_006615D2() * 4;
    func_006615B1((int *)(int)&local_8g, (int *)(int)&local_10c);
    local_8g = 160;
    local_10c = 120;
    for (local_4i = 0; local_4i < 21; local_4i++) {
        for (local_Ch = 0; local_Ch < 40; local_Ch++) {
            *(s16 *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24) = local_Ch * 8 + 4 - local_8g;
            *(s16 *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 2) = local_4i * 8 + 4 - local_10c;
            *(s16 *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 4) = local_14d;
            *(s16 *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 6) = rand() % 15;
            local_18f = rand();
            *(s16 *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 8) = local_Ch * 2 + (-40) - (local_Ch - 20 >> 1);
            *(s16 *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 10) = local_4i * 2 + (-48) - (local_18f & 3);
            local_18f %= 5;
            *(s16 *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 12) = -((32 - local_4i) * 2 * local_18f);
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) = local_4i * 0x800 | local_Ch * 8;
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 20) = *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) + 8 | local_1Ck;
        }
    }
    local_4i = 0;
    for (local_18f = 0; local_4i < 7; local_4i++, local_18f++) {
        local_Ch = 30;
        for (local_1Ck = 0; local_Ch < 40; local_Ch++, local_1Ck++) {
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) = local_18f * 0x800 | local_1Ck * 8;
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 20) &= ~0xffff;
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 20) |= *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) + 8;
        }
    }
    local_4i = 7;
    for (local_18f = 0; local_4i < 14; local_4i++, local_18f++) {
        local_Ch = 30;
        for (local_1Ck = 0; local_Ch < 40; local_Ch++, local_1Ck++) {
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) = local_18f * 0x800 | local_1Ck * 8;
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 20) &= ~0xffff;
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 20) |= *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) + 8;
        }
    }
    local_4i = 14;
    for (local_18f = 0; local_4i < 21; local_4i++, local_18f++) {
        local_Ch = 30;
        for (local_1Ck = 0; local_Ch < 40; local_Ch++, local_1Ck++) {
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) = local_18f * 0x800 | local_1Ck * 8;
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 20) &= ~0xffff;
            *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 20) |= *(int *)((char *)D_00B686D0 + local_4i * 960 + local_Ch * 24 + 16) + 8;
        }
    }
    for (local_4i = 0; local_4i < 15; local_4i++) {
        D_00B66698[local_4i].f04 = 0;
        D_00B66698[local_4i].f02 = 0;
        D_00B66698[local_4i].f00 = 0;
        local_Ch = local_4i * 48 + 72;
        local_18f = local_Ch * 2;
        D_00B66710[local_4i].f00 = rand() % local_18f - local_Ch;
        D_00B66710[local_4i].f02 = rand() % local_18f - local_Ch;
        D_00B66710[local_4i].f04 = rand() % local_18f - local_Ch;
    }
}

/* @draft 0x00566DD1 ff7 func_00566DD1 */
void func_00566DD1(void)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    S_00566DD1_m10 *local_10n;
    S_00566DD1_mC *local_Cj;
    int local_8h;
    S_00566DD1_m4 *local_4i;

    local_10n = (S_00566DD1_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (0) {
            local_24d = D_00B6D59C % 512;
            local_2Cl = (local_24d + 256) % 512;
            D_00B6D59C++;
            local_28f = 0;
            local_14a = 256;
            local_34k = 256;
            local_1Ce = 0;
            local_20e = 0;
            local_30 = 0;
            local_18c = -1;
            if (func_00429924(D_0089EE10)) {
                func_00669D29(local_24d, local_28f, local_14a, local_34k, local_1Ce, local_20e, local_30, 0x3f800000, local_18c, 0, func_00429924(D_0089EE10));
            }
            if (func_00429924(D_0089EE10)) {
                func_00669D29(local_2Cl, local_28f, local_14a, local_34k, local_1Ce, local_20e, local_30, 0x3f800000, local_18c, 0, func_00429924(D_0089EE10));
            }
        }
        switch (local_10n->f1C) {
        case 0:
            local_Cj = (S_00566DD1_mC *)(func_005BEBC0((int)func_005682E1) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cj->f14 = 0;
            local_Cj->f16 = 163;
            local_10n->f1C++;
            break;
        case 1:
            if (local_10n->f02 == 23) {
                D_00BEE214 |= 7;
                for (local_8h = 0; local_8h < 10; local_8h++) {
                    D_00BD2828[local_8h].f25 |= 6;
                }
            }
            if (local_10n->f02 == 24) {
                local_Cj = (S_00566DD1_mC *)(func_005BEBC0((int)func_00567815) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cj->f04 = 0;
                local_Cj->f06 = 0xfb8c;
                local_Cj->f08 = 0x4bc8;
                local_Cj->f0C = 256;
                local_Cj->f0E = 4;
                local_Cj->f10 = 0;
                local_Cj->f12 = 6;
                local_Cj->f14 = 0xe66;
                local_Cj = (S_00566DD1_mC *)(func_005BEBC0((int)func_00567815) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cj->f04 = 0;
                local_Cj->f06 = 0xfba0;
                local_Cj->f08 = 0x4a9c;
                local_Cj->f0C = 0;
                local_Cj->f0E = 3;
                local_Cj->f10 = 0;
                local_Cj->f12 = 4;
                local_Cj->f14 = 0xd99;
                local_10n->f1C++;
            }
            break;
        case 2:
            if (local_10n->f02 == 34) {
                local_4i = (S_00566DD1_m4 *)(func_005BEBC0((int)func_00567653) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i->f04 = 0xfaec;
                local_4i->f06 = 100;
                local_4i->f08 = 0x7d0;
                local_4i->f0C = 63;
                local_4i->f0E = 0xfff5;
                local_4i->f10 = 0xffde;
                local_4i->f14 = 0;
                local_4i->f16 = 32;
                local_4i->f18 = 0;
                local_4i->f1A = 24;
                local_4i->f1C = 512;
                local_4i->f1E = 0;
            }
            if (local_10n->f02 == 35) {
                local_4i = (S_00566DD1_m4 *)(func_005BEBC0((int)func_00567653) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i->f04 = 0xfaec;
                local_4i->f06 = 0xff9c;
                local_4i->f08 = 0x898;
                local_4i->f0C = 52;
                local_4i->f0E = 3;
                local_4i->f10 = 0xffc0;
                local_4i->f14 = 0;
                local_4i->f16 = 20;
                local_4i->f18 = 0;
                local_4i->f1A = 38;
                local_4i->f1C = 500;
                local_4i->f1E = 1;
            }
            if (local_10n->f02 == 37) {
                local_4i = (S_00566DD1_m4 *)(func_005BEBC0((int)func_00567653) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i->f04 = 0x514;
                local_4i->f06 = 80;
                local_4i->f08 = 0x708;
                local_4i->f0C = 0xffd9;
                local_4i->f0E = 0xfffc;
                local_4i->f10 = 0xffea;
                local_4i->f14 = 0;
                local_4i->f16 = 28;
                local_4i->f18 = 0;
                local_4i->f1A = 36;
                local_4i->f1C = 409;
                local_4i->f1E = 2;
                local_10n->f1C++;
            }
            break;
        case 3:
            if (local_10n->f02 == 90) {
                local_4i = (S_00566DD1_m4 *)(func_005BEBC0((int)func_005674A8) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i->f04 = 0xff38;
                local_4i->f06 = 0xffd8;
                local_4i->f08 = 512;
                local_4i->f14 = 0xfc00;
                local_4i->f16 = 17;
                local_4i->f1C = 0xb60;
                local_10n->f1C++;
            }
            break;
        case 4:
            if (local_10n->f02 == 225) {
                D_00BEE214 &= 0xf8;
                for (local_8h = 0; local_8h < 10; local_8h++) {
                    D_00BD2828[local_8h].f25 &= 0xf9;
                }
                local_10n->f1C++;
            }
        }
        if (local_10n->f02 == 250) {
            for (local_8h = 0; local_8h < 10; local_8h++) {
                if (D_00B6D590 & 1 << local_8h) {
                    func_005C00C8(local_8h);
                }
            }
        }
        if (local_10n->f02 >= 255) {
            local_10n->f00 = 0xffff;
            if (D_0089EE08 >= 0) {
                func_00429868(D_0089EE08);
                D_0089EE08 = -1;
            }
            if (D_0089EE0C >= 0) {
                func_00429868(D_0089EE0C);
                D_0089EE0C = -1;
            }
            if (D_0089EE10 >= 0) {
                func_00429868(D_0089EE10);
                D_0089EE10 = -1;
            }
            if (D_0089EE14 >= 0) {
                func_00429868(D_0089EE14);
                D_0089EE14 = -1;
            }
            func_0073BF7B(295, 15);
            func_0073BF7B(296, 15);
        }
        local_10n->f02++;
    }
}

/* @draft 0x005674A8 ff7 func_005674A8 */
void func_005674A8(void)
{
    s16 local_44j[2];
    s16 local_40h;
    int unused_3Cf;
    S_005674A8_m38 *local_38f;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38f = (S_005674A8_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44j[0] = 0x400;
    local_44j[1] = local_38f->f14;
    local_40h = 0;
    func_00662598((P_009E5084 *)(int)local_44j, (S_005D2B8F_C *)(int)local_34);
    *(int *)((char *)local_24e + 2) = local_38f->f04;
    *(int *)((char *)local_24e + 6) = local_38f->f06;
    *(int *)((char *)local_1Cf + 2) = local_38f->f08;
    local_8h = local_38f->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10a);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(0, D_00B6D598);
    local_14p->f04 = 128;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38f->f02 >= 135) {
        local_38f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_38f->f04 < 0) {
            local_38f->f04 += 2;
        }
        local_38f->f06 -= 3;
        local_38f->f08 += 80;
        if (local_38f->f02 < 60) {
            local_38f->f14 += local_38f->f16;
        }
        local_38f->f02++;
    }
}

/* @draft 0x00567653 ff7 func_00567653 */
void func_00567653(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_00567653_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_00567653_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = local_38e->f14;
    local_40k[1] = local_38e->f18;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(D_0089EE18[local_38e->f1E], D_00B6D598);
    local_14p->f04 = 0;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 65) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f04 += local_38e->f0C;
        local_38e->f06 += local_38e->f0E;
        local_38e->f08 += local_38e->f10;
        local_38e->f14 += local_38e->f16;
        local_38e->f18 += local_38e->f1A;
        local_38e->f02++;
    }
}

/* @draft 0x00567815 ff7 func_00567815 */
void func_00567815(void)
{
    s16 local_44j[2];
    s16 local_40h;
    S_00567815_m3C *local_3Cl;
    int local_38f;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cl = (S_00567815_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44j[0] = 0;
    local_44j[1] = local_3Cl->f10;
    local_40h = local_3Cl->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_44j, (S_00663133_8 *)(int)local_34);
    *(int *)((char *)local_24e + 2) = local_3Cl->f04;
    *(int *)((char *)local_24e + 6) = local_3Cl->f06;
    *(int *)((char *)local_1Cf + 2) = local_3Cl->f08;
    local_8h = local_3Cl->f14;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10a);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(5, D_00B6D598);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 48;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_3Cl->f02 >= 201) {
        local_3Cl->f00 = 0xffff;
        if (D_00B66788) {
            local_38f = func_005BEBC0((int)func_00567DB4) * 32 + (int)&D_00BECDC8[0].f00;
            D_00B66788 = 0;
            func_005679C7(6);
        }
    }
    if (D_00DB2454) {
    } else {
        local_3Cl->f0C += local_3Cl->f0E;
        local_3Cl->f10 += local_3Cl->f12;
        local_3Cl->f02++;
    }
}

/* @draft 0x005679C7 ff7 func_005679C7 */
void func_005679C7(int arg0)
{
    S_004A9F41_m10 *local_28k;
    s16 local_24i[2];
    s16 local_20f[2];
    s16 local_1Cg[2];
    s16 local_18e[2];
    s16 local_14c[2];
    s16 local_10a[2];
    s16 local_Ci[2];
    s16 local_8h[2];
    int local_4i;

    local_1Cg[0] = 0;
    local_1Cg[1] = 0;
    local_18e[0] = 240;
    local_18e[1] = 168;
    local_Ci[0] = 480;
    local_Ci[1] = 0;
    local_8h[0] = 80;
    local_8h[1] = 56;
    local_14c[0] = 480;
    local_14c[1] = 112;
    local_10a[0] = 80;
    local_10a[1] = 56;
    local_24i[0] = 480;
    local_24i[1] = 224;
    local_20f[0] = 80;
    local_20f[1] = 56;
    local_4i = 1;
    switch (D_0099E20C) {
    case 0:
        local_1Cg[0] = 0;
        local_1Cg[1] = 0;
        local_Ci[0] = 240;
        local_Ci[1] = 0;
        local_14c[0] = 240;
        local_14c[1] = 56;
        local_24i[0] = 240;
        local_24i[1] = 112;
        local_4i = 1;
        break;
    case 1:
        local_1Cg[0] = 160;
        local_1Cg[1] = 120;
        local_Ci[0] = 400;
        local_Ci[1] = 120;
        local_14c[0] = 400;
        local_14c[1] = 176;
        local_24i[0] = 400;
        local_24i[1] = 232;
        local_4i = 1;
        break;
    case 2:
        local_1Cg[0] = 0;
        local_1Cg[1] = 0;
        local_Ci[0] = 480;
        local_Ci[1] = 0;
        local_14c[0] = 480;
        local_14c[1] = 112;
        local_24i[0] = 480;
        local_24i[1] = 224;
        local_4i = 2;
    }
    if (D_0099F688) {
        local_28k = func_0042989E();
        if (local_28k) {
            local_28k->f00 = 0;
            local_28k->fC8 = 0;
            local_28k->fCC = 12;
            local_28k->fD0 = 1;
            local_28k->fD0 = 4;
            local_28k->fDC = local_1Cg[0];
            local_28k->fE0 = local_1Cg[1];
            local_28k->fE4 = local_18e[0];
            local_28k->fE8 = local_18e[1];
            local_28k->f10C = local_4i;
            local_28k->f110 = local_4i;
            D_0089EE08 = local_28k->f114;
        }
        local_28k = func_0042989E();
        if (local_28k) {
            local_28k->f00 = 0;
            local_28k->fC8 = 0;
            local_28k->fCC = 12;
            local_28k->fD0 = 1;
            local_28k->fD0 = 4;
            local_28k->fDC = local_Ci[0];
            local_28k->fE0 = local_Ci[1];
            local_28k->fE4 = local_8h[0];
            local_28k->fE8 = local_8h[1];
            local_28k->f10C = local_4i;
            local_28k->f110 = local_4i;
            D_0089EE0C = local_28k->f114;
        }
        local_28k = func_0042989E();
        if (local_28k) {
            local_28k->f00 = 0;
            local_28k->fC8 = 0;
            local_28k->fCC = 12;
            local_28k->fD0 = 1;
            local_28k->fD0 = 4;
            local_28k->fDC = local_14c[0];
            local_28k->fE0 = local_14c[1];
            local_28k->fE4 = local_10a[0];
            local_28k->fE8 = local_10a[1];
            local_28k->f10C = local_4i;
            local_28k->f110 = local_4i;
            D_0089EE10 = local_28k->f114;
        }
        local_28k = func_0042989E();
        if (local_28k) {
            local_28k->f00 = 0;
            local_28k->fC8 = 0;
            local_28k->fCC = 12;
            local_28k->fD0 = 1;
            local_28k->fD0 = 4;
            local_28k->fDC = local_24i[0];
            local_28k->fE0 = local_24i[1];
            local_28k->fE4 = local_20f[0];
            local_28k->fE8 = local_20f[1];
            local_28k->f10C = local_4i;
            local_28k->f110 = local_4i;
            D_0089EE14 = local_28k->f114;
        }
    }
}

/* @draft 0x00567DB4 ff7 func_00567DB4 */
void func_00567DB4(void)
{
    S_00567DB4_m8 *local_8a;
    P_00A21A58 *local_4i;

    local_8a = (S_00567DB4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = func_00660AC0(0);
    func_00567E1D((S_00567E1D_8 *)local_4i);
    if (local_8a->f02 >= 30) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f02++;
    }
}

/* @draft 0x00567E1D ff7 func_00567E1D */
void func_00567E1D(S_00567E1D_8 *arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_00567E1D_m4 *local_4i;

    arg0->f10 = 0xfff0;
    arg0->f12 = 0xfff0;
    arg0->f14 = 0;
    arg0->f18 = 16;
    arg0->f1A = 0xfff0;
    arg0->f1C = 0;
    arg0->f20 = 0xfff0;
    arg0->f22 = 16;
    arg0->f24 = 0;
    arg0->f28 = 16;
    arg0->f2A = 16;
    arg0->f2C = 0;
    for (local_8e = 0; local_8e < 15; local_8e++) {
        func_0066239E((P_00B3F1F0 *)((int)&D_00B66698[0].f00 + local_8e * 8), (S_00663133_8 *)((int)arg0 + local_8e * 30 + 78));
        if (!D_00DB2454) {
            D_00B66698[local_8e].f00 += D_00B66710[local_8e].f00;
            D_00B66698[local_8e].f02 += D_00B66710[local_8e].f02;
            D_00B66698[local_8e].f04 += D_00B66710[local_8e].f04;
        }
    }
    local_4i = (S_00567E1D_m4 *)func_00666D07();
    for (local_8e = 0; local_8e < 21; local_8e++) {
        for (local_Cd = 0; local_Cd < 40; local_Cd++) {
            arg0->f42 = *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24) * 4;
            arg0->f46 = *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 2) * 4;
            arg0->f4A = *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 4);
            func_00663133((S_00663133_8 *)((int)arg0 + *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 6) * 30 + 78));
            func_006631C7((S_00660E0B_8 *)((int)arg0 + 48));
            func_00666D40();
            func_0066749B((P_00A9D7E0 *)((int)arg0 + 16), (P_00A488B4 *)((int)arg0 + 24), (P_00A488B4 *)((int)arg0 + 32));
            func_006674CD();
            if (!D_00DB2454) {
                local_10i = *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 12);
                *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24) += *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 8);
                *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 2) += *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 10);
                *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 4) += local_10i;
                *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 10) += 5;
                local_10i -= local_10i >> 4;
                *(s16 *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 12) = local_10i;
            }
            func_0066750E((int *)((int)arg0 + 12));
            if (arg0->f0C & 0x60000) {
                continue;
            }
            func_006674EE((S_006670D7_8 *)((int)arg0 + 40));
            func_006674FB();
            local_10i = *(int *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 16);
            local_4i->f04 = (int)D_00808080;
            local_4i->f0C = local_10i;
            local_4i->f14 = *(int *)((char *)D_00B686D0 + local_8e * 960 + local_Cd * 24 + 20);
            local_4i->f1C = local_10i + 0x800;
            local_4i->f24 = local_10i + 0x808;
            local_4i->f00 = local_4i->f00 & 0xffffff | 0x9000000;
            *(u8 *)((char *)local_4i + 7) = 44;
            if (local_Cd < 30) {
                func_00666D6A(11, 4, func_00429924(D_0089EE08));
            } else if (local_8e < 7) {
                func_00666D6A(11, 4, func_00429924(D_0089EE0C));
            } else if (local_8e < 14) {
                func_00666D6A(11, 4, func_00429924(D_0089EE10));
            } else {
                func_00666D6A(11, 4, func_00429924(D_0089EE14));
            }
            func_00669EEE((S_00669EEE_m64 *)local_4i);
        }
    }
    D_00C10118 = (S_0044246C_m50 *)local_4i;
}

/* @draft 0x005682E1 ff7 func_005682E1 */
void func_005682E1(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_005682E1_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_005682E1_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = 0;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = -170;
    *(int *)((char *)local_24e + 6) = -130;
    *(int *)((char *)local_1Ce + 2) = 512;
    local_8h = local_38e->f14;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(4, D_00B6D598);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 50) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_38e->f02 < 20) {
            local_38e->f14 += local_38e->f16;
        }
        if (local_38e->f02 == 30) {
            local_38e->f16 = local_38e->f14 / 20;
        }
        if (local_38e->f02 > 30) {
            local_38e->f14 -= local_38e->f16;
        }
        local_38e->f02++;
    }
}

/* @draft 0x0056847F ff7 func_0056847F */
void func_0056847F(void)
{
    S_0056847F_m24 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    P_00A21A58 *local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_24k = (S_0056847F_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10 = func_00660AC0(0);
    func_00568797((S_00568797_8 *)local_10, local_24k->f02);
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 30 && local_24k->f02 <= 215) {
            if (local_24k->f02 < 100) {
                local_4i = 7;
                local_8h = local_24k->f02;
            } else if (local_24k->f02 < 140) {
                local_4i = 10;
                local_8h = local_24k->f02 * 4;
            } else if (local_24k->f02 < 160) {
                local_4i = 14;
                local_8h = local_24k->f02 * 8;
            } else {
                local_4i = 18;
                local_8h = local_24k->f02 * 16 + local_24k->f02;
            }
            for (local_Ci = 0; local_Ci < local_4i; local_Ci++) {
                local_14b = 0;
                for (local_18e = -1; local_14b < 300; local_14b++) {
                    if (!D_00B66790[local_14b].f06) {
                        local_18e = local_14b;
                        break;
                    }
                }
                if (local_18e < 0) {
                    break;
                }
                D_00B66790[local_18e].f00 = 0;
                D_00B66790[local_18e].f02 = 0xfbb4;
                D_00B66790[local_18e].f04 = 0x4e20;
                D_00B66790[local_18e].f06 = 1;
                local_1Cj = 0xaaa;
                local_20i = local_1Cj * 2;
                local_10->f220 = rand() % local_20i - local_1Cj;
                local_10->f224 = rand() % local_20i - local_1Cj;
                local_10->f228 = -(rand() % 0x1000);
                func_00663370((P_00A21A58 *)((int)local_10 + 544), (P_00A21A58 *)((int)local_10 + 544));
                local_1Cj = local_24k->f02 + (local_24k->f02 >> 1) + rand() % 170 + 100;
                D_00B66790[local_18e].f08 = local_1Cj * local_10->f220 >> 12;
                D_00B66790[local_18e].f0A = local_1Cj * local_10->f224 >> 12;
                D_00B66790[local_18e].f0C = local_1Cj * local_10->f228 >> 12;
                D_00B66790[local_18e].f0E = local_8h;
                *(u8 *)((char *)D_00B66790 + local_18e * 20 + 16) = (local_10->f220 & 0x3f) + 72;
                *(u8 *)((char *)D_00B66790 + local_18e * 20 + 17) = (local_10->f224 & 0x3f) + 74;
                *(u8 *)((char *)D_00B66790 + local_18e * 20 + 18) = (local_10->f228 & 0x3f) + 68;
            }
        }
        if (local_24k->f02 >= 225) {
            local_24k->f00 = 0xffff;
        }
        local_24k->f02++;
    }
}

/* WHAT IT DOES: Moves and draws the 300 streaks of the effect.
 * HOW: Streaks younger than 10 frames only move. The others are projected at their place and at
 *      a second point on the line from there to a fixed far point, and drawn as one line
 *      between the two. One that leaves the screen is switched off. The speed along z and the
 *      length of the streak grow.
 * Entry: the work memory, the frame number.
 * Exit: nothing. */
/* @implements 0x00568797 ff7 func_00568797 */
void func_00568797(S_00568797_8 *arg0, int arg1)
{
    float local_38j;
    float local_34i;
    int local_30f[5];
    int local_1Cg;
    int local_18e;
    S_00568797_m14 *local_14c;
    float local_10a;
    float local_Ci;
    int unused_8k;
    float local_4i;

    arg0->f40 = 0x1000;
    arg0->f38 = 0x1000;
    arg0->f30 = 0x1000;
    arg0->f3E = 0;
    arg0->f3C = 0;
    arg0->f3A = 0;
    arg0->f36 = 0;
    arg0->f34 = 0;
    arg0->f32 = 0;
    arg0->f4A = 0;
    arg0->f46 = 0;
    arg0->f42 = 0;
    arg0->f28 = 0;
    arg0->f2A = 0xfbb4;
    arg0->f2C = 0x4e20;
    func_00663133((S_00663133_8 *)((int)arg0 + 48));
    func_006631C7((S_00660E0B_8 *)((int)arg0 + 48));
    func_00666D40();
    local_14c = (S_00568797_m14 *)func_00666D07();
    for (local_18e = 0; local_18e < 300; local_18e++) {
        if (!D_00B66790[local_18e].f06) {
            continue;
        }
        if (D_00B66790[local_18e].f06 < 10) {
            if (!D_00DB2454) {
                D_00B66790[local_18e].f00 += D_00B66790[local_18e].f08;
                D_00B66790[local_18e].f02 += D_00B66790[local_18e].f0A;
                D_00B66790[local_18e].f04 += D_00B66790[local_18e].f0C;
                D_00B66790[local_18e].f06++;
            }
            continue;
        }
        *(Block8 *)((char *)arg0 + 16) = *(Block8 *)((char *)D_00B66790 + local_18e * 20);
        arg0->f220 = arg0->f28 - arg0->f10;
        arg0->f224 = arg0->f2A - arg0->f12;
        arg0->f228 = arg0->f2C - arg0->f14;
        func_0066748E((P_00A9D7E0 *)((int)arg0 + 16));
        func_006674BA();
        func_00666ACA(0, (int)&local_10a);
        local_1Cg = D_00B66790[local_18e].f0E;
        arg0->f18 = arg0->f10 + (local_1Cg * arg0->f220 >> 12);
        arg0->f1A = arg0->f12 + (local_1Cg * arg0->f224 >> 12);
        arg0->f1C = arg0->f14 + (local_1Cg * arg0->f228 >> 12);
        func_0066750E((int *)((int)arg0 + 12));
        if (local_4i > 0.0f) {
            local_38j = local_10a / local_4i;
            local_34i = local_Ci / local_4i;
            if (local_38j < -80.0f || (local_38j > 720.0f || (local_34i < -80.0f || (local_34i > 400.0f || arg0->f0C & 0x60000)))) {
                D_00B66790[local_18e].f06 = 0;
                continue;
            }
        } else {
            D_00B66790[local_18e].f06 = 0;
            continue;
        }
        func_0066748E((P_00A9D7E0 *)((int)arg0 + 24));
        func_006674BA();
        func_00666ACA(0, (int)local_30f);
        local_14c->f04 = D_00B66790[local_18e].f10;
        local_14c->f0C = 0x10304;
        if (!D_00DB2454) {
            D_00B66790[local_18e].f00 += D_00B66790[local_18e].f08;
            D_00B66790[local_18e].f02 += D_00B66790[local_18e].f0A;
            D_00B66790[local_18e].f04 += D_00B66790[local_18e].f0C;
            D_00B66790[local_18e].f0C += D_00B66790[local_18e].f0C >> 2;
            D_00B66790[local_18e].f0C -= arg1 >> 1;
            local_1Cg += (local_1Cg >> 5) + (arg1 >> 1);
        }
        D_00B66790[local_18e].f0E = local_1Cg;
        local_14c->f00 = local_14c->f00 & 0xffffff | 0x4000000;
        *(u8 *)((char *)local_14c + 7) = 82;
        func_00666BBB(0, (int)&local_10a);
        func_00666BBB(1, (int)local_30f);
        func_00669EEE((S_00669EEE_m64 *)local_14c);
    }
    D_00C10118 = (S_0044246C_m50 *)local_14c;
}

/* @draft 0x00568C6C ff7 func_00568C6C */
void func_00568C6C(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 400; local_4i++) {
        D_00B66790[local_4i].f06 = 0;
    }
}
