#include "game.h"

/* @draft 0x00549CC0 ff7 func_00549CC0 */
void func_00549CC0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5FF70) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_0089BE40;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/NONOSI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5FF70, local_18e);
    }
}

/* @draft 0x00549D50 ff7 func_00549D50 */
void func_00549D50(int arg0, int arg1)
{
    func_00549CC0();
    D_00B5FF74 = 0;
    func_00549D73(arg0, arg1);
}

/* @draft 0x00549D73 ff7 func_00549D73 */
void func_00549D73(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_00549E19);
    func_00430CA2(289, arg1, 64);
    func_00549DA8();
}

/* @draft 0x00549DA8 ff7 func_00549DA8 */
void func_00549DA8(void)
{
    s16 local_Cd;
    int unused_8l[2];

    for (local_Cd = 0; local_Cd < 128; local_Cd++) {
        D_00B5FB68[local_Cd].f04 = 0;
        D_00B5FB68[local_Cd].f02 = 0;
        D_00B5FB68[local_Cd].f00 = 0;
        func_005D2F8C(-150, 50, (P_00BADF18 *)((int)&D_00B5F768[0].f00 + local_Cd * 8));
    }
}

/* @draft 0x00549E19 ff7 func_00549E19 */
void func_00549E19(int arg0, int arg1)
{
    S_00549E19_m8 *local_8a;
    int unused_4m;

    local_8a = (S_00549E19_m8 *)(func_005BEBC0((int)func_00549E91) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
}

/* @draft 0x00549E91 ff7 func_00549E91 */
void func_00549E91(void)
{
    S_00549E91_m1C *local_1Ck;
    int unused_18a;
    s16 local_14e;
    int unused_10l;
    S_00549E91_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_00549E91_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_Cj->f02 < 15 && !(local_Cj->f02 % 3)) {
            local_1Ck = (S_00549E91_m1C *)(func_005BEBC0((int)func_0054A4BD) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = local_Cj->f04;
            local_1Ck->f06 = local_Cj->f06;
            local_1Ck->f08 = local_Cj->f08;
            local_1Ck->f0C = (local_Cj->f0C - local_Cj->f04) / 20;
            local_1Ck->f0E = (local_Cj->f0E - local_Cj->f06) / 20;
            local_1Ck->f10 = (local_Cj->f10 - local_Cj->f08) / 20;
            local_1Ck->f14 = 0;
            local_1Ck->f18 = 0;
            local_1Ck->f1A = 0x400;
            local_1Ck->f1C = 0;
            local_1Ck->f16 = local_Cj->f02 / 3;
            local_1Ck = (S_00549E91_m1C *)(func_005BED02((int)func_0054A2A3) * 32 + (int)&D_00BEDA50[0].f00);
            local_1Ck->f04 = local_Cj->f04 + rand() % 400 + (-200);
            local_1Ck->f06 = local_Cj->f06 + rand() % 400 + (-200);
            local_1Ck->f08 = local_Cj->f08 + rand() % 400 + (-200);
        }
        if (local_Cj->f02 == 50) {
            local_1Ck = (S_00549E91_m1C *)(func_005BEBC0((int)func_0054A386) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = local_Cj->f0C;
            local_1Ck->f06 = local_Cj->f0E;
            local_1Ck->f08 = local_Cj->f10;
        }
        if (local_Cj->f02 == 50) {
            func_005C00C8(local_Cj->f1C);
        }
        if (local_Cj->f02 > 40 && local_Cj->f02 < 48) {
            for (local_14e = 0; local_14e < 2; local_14e++) {
                local_1Ck = (S_00549E91_m1C *)(func_005BED02((int)func_0054A1D2) * 32 + (int)&D_00BEDA50[0].f00);
                func_005D2D70(local_Cj->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
                local_1Ck->f04 += rand() % 1000 - 500;
                local_1Ck->f06 += rand() % 1000 - 500;
                local_1Ck->f08 += rand() % 1000 - 500;
            }
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 80) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054A1D2 ff7 func_0054A1D2 */
void func_0054A1D2(void)
{
    S_0054A1D2_m4 *local_4i;

    local_4i = (S_0054A1D2_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_0089BEE0 = func_00688985(7, D_00B5FF70);
    D_0089BEE4 = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_0089BEEC = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089BEE0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_0089BEE0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089BEE0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054A2A3 ff7 func_0054A2A3 */
void func_0054A2A3(void)
{
    S_0054A2A3_m4 *local_4i;

    local_4i = (S_0054A2A3_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_0089BEF0 = func_00688985(6, D_00B5FF70);
    D_0089BEF4 = func_00688945(6, D_00B5FF70);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089BEFC = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089BEF0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f06 -= 20;
        if (D_0089BEF0) {
            local_4i->f02++;
            if (local_4i->f02 >= D_0089BEF0->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0054A386 ff7 func_0054A386 */
void func_0054A386(void)
{
    int local_5Cm[4];
    int local_4Ck[2];
    int local_44e[2];
    int unused_3Cc[2];
    S_0054A386_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0054A386_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089BF00 = func_00688905(5, D_00B5FF70);
    func_00662598((P_009E5084 *)D_00B5FF78, (S_005D2B8F_C *)(int)local_5Cm);
    local_8h = local_34e->f02 * 0x640;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_5Cm, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_4Ck + 2) = local_34e->f04;
    *(int *)((char *)local_4Ck + 6) = local_34e->f06;
    *(int *)((char *)local_44e + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cm, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_0089BF0A = 128 - local_34e->f02 * 6;
    D_00B5FF6C = func_005D1B14((S_005D1B14_8 *)&D_0089BF00, D_00BD27D8 + 112, 12, D_00B5FF6C);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054A4BD ff7 func_0054A4BD */
void func_0054A4BD(void)
{
    s16 local_94h[2];
    s16 local_90i;
    s16 local_8Ci;
    s16 local_88g;
    int unused_84l[8];
    int local_64f[4];
    int local_54c[2];
    int local_4Cg[2];
    S_0054A4BD_m44 *local_44a;
    int unused_40l[3];
    S_0054A4BD_m34 *local_34p;
    int local_30a[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34p = (S_0054A4BD_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8Ci = func_00661FF8(local_34p->f14) * local_34p->f18 >> 12;
    local_88g = func_00661FBD(local_34p->f14) * local_34p->f18 >> 12;
    local_94h[0] = local_34p->f1C;
    local_94h[1] = local_34p->f14;
    local_90i = 0;
    func_00662598((P_009E5084 *)(int)local_94h, (S_005D2B8F_C *)(int)local_64f);
    local_8h = local_34p->f1A;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_64f, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_54c + 2) = local_34p->f04 + local_8Ci;
    *(int *)((char *)local_54c + 6) = local_34p->f06;
    *(int *)((char *)local_4Cg + 2) = local_34p->f08 + local_88g;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64f, (S_00660E0B_8 *)(int)local_30a);
    func_00662E1F(0, 0, 0);
    D_0089BF30 = func_00688905(D_0089BF40[local_34p->f16], D_00B5FF70);
    func_00663133((S_00663133_8 *)(int)local_30a);
    func_006631C7((S_00660E0B_8 *)(int)local_30a);
    D_00B5FF6C = func_005D1B14((S_005D1B14_8 *)&D_0089BF30, D_00BD27D8 + 112, 12, D_00B5FF6C);
    if (D_00DB2454) {
    } else {
        if (local_34p->f02 < 20) {
            local_34p->f04 += local_34p->f0C;
            local_34p->f06 += local_34p->f0E;
            local_34p->f08 += local_34p->f10;
            local_34p->f1A += 192;
            local_34p->f18 = func_00661FF8(local_34p->f02 * 60) * 1000 >> 12;
            local_34p->f1C += 190;
        }
        if (local_34p->f02 >= 20 && local_34p->f02 <= 40) {
            local_34p->f18 -= 30;
        }
        if (local_34p->f02 == 40 && local_34p->f16 == 4) {
            local_44a = (S_0054A4BD_m44 *)(func_005BEBC0((int)func_0054A7B6) * 32 + (int)&D_00BECDC8[0].f00);
            local_44a->f04 = local_34p->f04;
            local_44a->f06 = local_34p->f06;
            local_44a->f08 = local_34p->f08;
            local_44a->f06 += 200;
            D_00B5FF74 = 1;
        }
        if (D_00B5FF74 == 1) {
            local_34p->f00 = 0xffff;
        }
        local_34p->f14 += 256;
        local_34p->f02++;
    }
}

/* @draft 0x0054A7B6 ff7 func_0054A7B6 */
void func_0054A7B6(void)
{
    int local_6C[8];
    int local_4Ck[4];
    int local_3C[2];
    int local_34e[2];
    s16 local_2Cf[2];
    s16 local_28a;
    S_0054A7B6_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0054A7B6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00B5FF80, (S_005D2B8F_C *)(int)local_4Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_4Ck, (P_00A97BB4 *)D_0089BF20);
    *(int *)((char *)local_3C + 2) = local_24o->f04;
    *(int *)((char *)local_3C + 6) = local_24o->f06;
    *(int *)((char *)local_34e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Ck, (S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    local_2Cf[0] = local_24o->f02 * 512;
    local_28a = 0;
    local_2Cf[1] = local_28a;
    func_00662598((P_009E5084 *)(int)local_2Cf, (S_005D2B8F_C *)(int)local_6C);
    D_0089BF1A = local_24o->f02 * 200;
    D_00B5FF6C = func_0054A8DF((S_0054A8DF_8 *)D_0089BF10, D_00BD27D8 + 112, 12, (int)D_00B5FF6C, (S_0054A8DF_18 *)&D_00B5FB68[0].f00, (S_005D2B8F_C *)(int)local_20m, (S_005D2B8F_C *)(int)local_6C);
    if (D_00DB2454) {
    } else {
        func_0054AFC5();
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054A8DF ff7 func_0054A8DF */
S_0044246C_m50 *func_0054A8DF(S_0054A8DF_8 *arg0, int arg1, int arg2, int arg3, S_0054A8DF_18 *arg4, S_005D2B8F_C *arg5, S_005D2B8F_C *arg6)
{
    int local_4Cl;
    S_00663133_8 *local_48j;
    int unused_44c;
    S_0054A8DF_m40 *local_40i;
    int local_3Ci;
    P_00A9D7E0 *local_38f;
    S_0054A8DF_m34 *local_34;
    s16 local_30e;
    int local_2Ch[2];
    S_0054A8DF_m40 *local_24b;
    int unused_20m;
    int local_1Cc;
    S_0054A8DF_m18 *local_18a;
    int local_14n;
    s16 local_10o;
    S_0054A8DF_mC *local_Ck;
    int unused_8l;
    S_0054A8DF_m4 *local_4i;

    local_38f = (P_00A9D7E0 *)func_00660AC0(192);
    local_48j = (S_00663133_8 *)((int)local_38f + 40);
    local_14n = (int)arg0->f00 + 4;
    local_34 = (S_0054A8DF_m34 *)(local_14n + *arg0->f00);
    local_40i = (S_0054A8DF_m40 *)func_00666D07();
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 2;
    local_10o = local_34->f00 & 0x19f | arg0->f0C;
    *(int *)&local_34 += 2;
    local_4i = (S_0054A8DF_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0054A8DF_mC *)(local_14n + local_34->f02);
    local_18a = (S_0054A8DF_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0054A8DF_m4 *)(local_14n + local_34->f10);
        local_Ck = (S_0054A8DF_mC *)(local_14n + local_34->f12);
        local_18a = (S_0054A8DF_m18 *)(local_14n + local_34->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_40i->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_4Cl);
            local_40i->f0C = local_34->f08;
            local_40i->f14 = local_34->f0C;
            local_40i->f1C = local_34->f0E;
            local_40i->f16 = local_10o;
            if (arg0->f04 & 0x80) {
                local_30e = local_34->f06 & 0xff;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            } else {
                local_30e = arg0->f0A;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            }
            *(u8 *)((char *)local_40i + 7) |= arg0->f04 & 8 ? 2 : 0;
            func_00669EEE((S_00669EEE_m64 *)local_40i);
        }
        *(int *)&local_34 += 16;
    }
    *(int *)&local_34 += 4;
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 4;
    local_24b = local_40i;
    local_4i = (S_0054A8DF_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0054A8DF_mC *)(local_14n + local_34->f02);
    local_18a = (S_0054A8DF_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0054A8DF_m4 *)(local_14n + local_34->f14);
        local_Ck = (S_0054A8DF_mC *)(local_14n + local_34->f16);
        local_18a = (S_0054A8DF_m18 *)(local_14n + local_34->f18);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_24b->f00 = 0x6000000;
            func_0066752E((int *)(int)&local_4Cl);
            func_0066BDE1((S_0066BCF7_8 *)((int)local_34 + 8), (S_0066BCF7_8 *)((int)local_34 + 12), (S_0066BCF7_8 *)((int)local_34 + 16), arg0->f0A, (P_00A76A28 *)((int)local_24b + 4), (P_00A76A28 *)((int)local_24b + 12), (P_00A76A28 *)((int)local_24b + 20));
            *(u8 *)((char *)local_24b + 7) = arg0->f04 & 8 ? 50 : 48;
            func_00669EEE((S_00669EEE_m64 *)local_24b);
        }
        *(int *)&local_34 += 20;
    }
    return (S_0044246C_m50 *)local_24b;
}

/* @draft 0x0054AFC5 ff7 func_0054AFC5 */
void func_0054AFC5(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 128; local_4i++) {
        D_00B5FB68[local_4i].f00 += D_00B5F768[local_4i].f00;
        D_00B5FB68[local_4i].f02 += D_00B5F768[local_4i].f02;
        D_00B5FB68[local_4i].f04 += D_00B5F768[local_4i].f04;
        D_00B5F768[local_4i].f02 += 20;
        if (D_00B5FB68[local_4i].f02 > 0) {
            D_00B5FB68[local_4i].f02 = 0;
            D_00B5F768[local_4i].f02 = -D_00B5F768[local_4i].f02;
        }
    }
}
