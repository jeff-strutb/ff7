#include "game.h"

/* @draft 0x0052F0E0 ff7 func_0052F0E0 */
void func_0052F0E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B50164) {
        local_E4o = 14;
        local_4i = (S_00428FFC_mC *)D_00896CE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/yami", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B50164, local_18e);
    }
}

/* @draft 0x0052F170 ff7 func_0052F170 */
void func_0052F170(int arg0, int arg1)
{
    func_0052F0E0();
    func_0052F18A(arg0, arg1);
}

/* @draft 0x0052F18A ff7 func_0052F18A */
void func_0052F18A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_0052F1BA);
    func_00430CA2(130, arg1, 64);
}

/* @draft 0x0052F1BA ff7 func_0052F1BA */
void func_0052F1BA(int arg0, int arg1)
{
    S_0052F1BA_m4 *local_4i;

    local_4i = (S_0052F1BA_m4 *)(func_005BEBC0((int)func_0052F230) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0052F230 ff7 func_0052F230 */
void func_0052F230(void)
{
    int unused_54d[2];
    int local_4Cj;
    s16 local_48h[2];
    s16 local_44e;
    int local_40g[4];
    int local_30d[2];
    int local_28e[2];
    S_0052F230_m20 *local_20b;
    int unused_1Cp;
    s16 local_18p;
    s16 local_14a[2];
    s16 local_10n;
    S_0052F230_mC *local_Cj;
    int unused_8k;
    s16 local_4i;

    local_Cj = (S_0052F230_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            local_20b = (S_0052F230_m20 *)(func_005BEBC0((int)func_0052F7A7) * 32 + (int)&D_00BECDC8[0].f00);
            local_20b->f04 = local_Cj->f04;
            local_20b->f06 = local_Cj->f06;
            local_20b->f08 = local_Cj->f08;
            local_20b->f14 = func_00662033(local_Cj->f0C - local_Cj->f04, local_Cj->f10 - local_Cj->f08);
            local_20b->f0C = (local_Cj->f0C - local_Cj->f04) / 15;
            local_20b->f0E = (local_Cj->f0E - local_Cj->f06) / 15;
            local_20b->f10 = (local_Cj->f10 - local_Cj->f08) / 15;
            local_20b->f1A = 20;
        }
        if (local_Cj->f02 == 35) {
            for (local_18p = 0; local_18p < 16; local_18p++) {
                local_20b = (S_0052F230_m20 *)(func_005BEBC0((int)func_0052F695) * 32 + (int)&D_00BECDC8[0].f00);
                local_20b->f04 = local_Cj->f0C;
                local_20b->f06 = local_Cj->f0E;
                local_20b->f08 = local_Cj->f10;
                local_4i = rand() % 0x1000;
                local_48h[0] = func_00661FBD(local_4i) * 60 >> 12;
                local_48h[1] = func_00661FF8(local_4i) * 60 >> 12;
                local_44e = 0;
                local_10n = 0;
                local_14a[0] = local_10n;
                local_14a[1] = local_18p * 256;
                func_00662598((P_009E5084 *)(int)local_14a, (S_005D2B8F_C *)(int)local_40g);
                *(int *)((char *)local_28e + 2) = 0;
                *(int *)((char *)local_30d + 6) = *(int *)((char *)local_28e + 2);
                *(int *)((char *)local_30d + 2) = *(int *)((char *)local_30d + 6);
                func_00663133((S_00663133_8 *)(int)local_40g);
                func_006631C7((S_00660E0B_8 *)(int)local_40g);
                func_00662A63((P_009E5084 *)(int)local_48h, (S_00662A63_C *)((int)local_20b + 12), (int *)(int)&local_4Cj);
                local_20b->f18 = rand() % 0x1000;
            }
            func_005C00C8(local_Cj->f1C);
            func_00430CA2(250, local_Cj->f1C, 64);
        }
        if (local_Cj->f02 == 33) {
            for (local_18p = 0; local_18p < 3; local_18p++) {
                local_20b = (S_0052F230_m20 *)(func_005BEBC0((int)func_0052F5CC) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_20b + 4));
                local_20b->f04 += rand() % 1000 - 500;
                local_20b->f06 += rand() % 1000 - 500;
                local_20b->f08 += rand() % 1000 - 500;
            }
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 45) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052F5CC ff7 func_0052F5CC */
void func_0052F5CC(void)
{
    int unused_8d;
    S_0052F5CC_m4 *local_4i;

    local_4i = (S_0052F5CC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00896E0C = local_4i->f02;
    D_00896E04 = func_00688945(13, D_00B50164);
    D_00896E00 = func_00688985(13, D_00B50164);
    D_00B50160 = func_005D1F6B((S_005D1F6B_8 *)&D_00896E00, D_00BD27D8 + 112, 12, D_00B50160);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == D_00896E00->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052F695 ff7 func_0052F695 */
void func_0052F695(void)
{
    S_00663133_8 *local_Cb;
    int unused_8g;
    S_0052F695_m4 *local_4i;

    local_4i = (S_0052F695_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, 0);
    D_00896E1C = local_4i->f02;
    if (local_Cb->f1A > 0) {
        D_00896E14 = func_00688945(12, D_00B50164);
        D_00896E10 = func_00688985(12, D_00B50164);
        D_00B50160 = func_005D1F6B((S_005D1F6B_8 *)&D_00896E10, D_00BD27D8 + 112, 12, D_00B50160);
    }
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == D_00896E10->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052F7A7 ff7 func_0052F7A7 */
void func_0052F7A7(void)
{
    int local_94h;
    s16 local_90i[2];
    s16 local_8Ci;
    s16 local_88f[2];
    s16 local_84g;
    S_00669EEE_m64 *local_80e;
    int local_7C;
    int local_78e[4];
    int local_68[2];
    int local_60d[2];
    s16 local_58d;
    int unused_54m;
    s16 local_50b;
    int local_4Cb;
    s16 local_48o;
    s16 local_44p;
    S_0052F7A7_m40 *local_40n;
    int unused_3C;
    int local_38n[8];
    int local_18l[4];
    s16 local_8i[2];
    s16 local_4i;

    local_40n = (S_0052F7A7_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_90i[0] = 0xfc00;
    local_90i[1] = 0xfc00;
    local_8Ci = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_90i, (S_00663133_8 *)(int)local_78e);
    func_0066217C(local_40n->f14, (S_005D2B8F_C *)(int)local_78e);
    func_00662E50((S_005D2B8F_C *)(int)local_78e, (P_00A97BB4 *)D_00896E20);
    *(int *)((char *)local_68 + 2) = local_40n->f04;
    *(int *)((char *)local_68 + 6) = local_40n->f06;
    *(int *)((char *)local_60d + 2) = local_40n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78e, (S_00660E0B_8 *)(int)local_38n);
    func_00663133((S_00663133_8 *)(int)local_38n);
    func_006631C7((S_00660E0B_8 *)(int)local_38n);
    if (local_40n->f02 < 10) {
        local_58d = 0;
    } else if (local_40n->f02 >= 19) {
        local_58d = 9;
    } else {
        local_58d = local_40n->f02 - 10;
    }
    D_00896E30 = func_00688905(D_00896E60[local_58d], D_00B50164);
    func_00662E1F(0, 0, 0);
    D_00B50160 = func_005D1B14((S_005D1B14_8 *)&D_00896E30, D_00BD27D8 + 112, 12, D_00B50160);
    local_90i[1] = local_40n->f14;
    local_8Ci = 0;
    local_90i[0] = local_8Ci;
    local_88f[1] = 0;
    local_88f[0] = local_88f[1];
    local_84g = 0xff9c;
    func_00662598((P_009E5084 *)(int)local_90i, (S_005D2B8F_C *)(int)local_78e);
    *(int *)((char *)local_68 + 2) = local_40n->f04;
    *(int *)((char *)local_68 + 6) = local_40n->f06;
    *(int *)((char *)local_60d + 2) = local_40n->f08;
    func_00663133((S_00663133_8 *)(int)local_78e);
    func_006631C7((S_00660E0B_8 *)(int)local_78e);
    func_00662A63((P_009E5084 *)(int)local_88f, (S_00662A63_C *)(int)local_88f, (int *)(int)&local_94h);
    func_005D2AB4((P_009E5084 *)(int)local_88f, 0x2000, 0);
    D_00896E44 = func_00688945(10, D_00B50164);
    D_00896E40 = func_00688985(10, D_00B50164);
    D_00896E4C = local_40n->f02 % D_00896E40->f00->f04;
    D_00B50160 = func_005D1F6B((S_005D1F6B_8 *)&D_00896E40, D_00BD27D8 + 112, 12, D_00B50160);
    if (local_40n->f02 >= 20) {
        local_8i[0] = local_88f[0];
        local_8i[1] = local_88f[1];
        local_4i = local_84g;
        local_48o = -func_00661FF8(local_40n->f14) * (local_40n->f02 % 2 * 100 + 100) >> 12;
        local_44p = -func_00661FBD(local_40n->f14) * (local_40n->f02 % 2 * 100 + 100) >> 12;
        for (local_50b = 0; local_50b < 12; local_50b++) {
            func_005D2AB4((P_009E5084 *)(int)local_8i, 0x2000, 0);
            D_00896E5C = local_50b >> 1;
            D_00896E44 = func_00688945(11, D_00B50164);
            D_00896E40 = func_00688985(11, D_00B50164);
            D_00B50160 = func_005D1F6B((S_005D1F6B_8 *)D_00896E50, D_00BD27D8 + 112, 12, D_00B50160);
            local_8i[0] += local_48o;
            local_4i += local_44p;
        }
    }
    if (D_00DB2454) {
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        for (local_50b = 0; local_50b < 10; local_50b++) {
            local_8i[0] = local_88f[0] + rand() % 400 + (-200);
            local_8i[1] = local_88f[1] + rand() % 400 + (-200);
            local_4i = local_84g + rand() % 400 + (-200);
            local_80e = (S_00669EEE_m64 *)(int)local_18l;
            local_80e->f00 = local_80e->f00 & 0xffffff | 0x2000000;
            local_80e->f07 = 104;
            local_80e->f07 = 106;
            local_7C = func_00667605((P_00A9D7E0 *)(int)local_8i, (int)&local_4Cb, (int *)(int)&local_94h);
            if (local_7C > 0) {
                local_80e->f04 = 128;
                local_80e->f05 = 64;
                local_80e->f06 = 32;
                func_00669EEE(local_80e);
            }
        }
        if (local_40n->f02 < 20) {
            local_40n->f04 += local_40n->f0C >> 3;
            local_40n->f06 += (local_40n->f0E >> 3) + local_40n->f1A;
            local_40n->f08 += local_40n->f10 >> 3;
            local_40n->f1A--;
        }
        if (local_40n->f02 >= 20) {
            local_40n->f04 += local_40n->f0C;
            local_40n->f06 += local_40n->f0E - 10;
            local_40n->f08 += local_40n->f10;
        }
        local_40n->f02++;
        if (local_40n->f02 == 33) {
            local_40n->f00 = 0xffff;
        }
    }
}
