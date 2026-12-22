#include "game.h"

/* @draft 0x005560A0 ff7 func_005560A0 */
void func_005560A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B607E8) {
        local_E4o = 23;
        local_4i = (S_00428FFC_mC *)D_0089D920;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/B_2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B607E8, local_18e);
    }
}

/* @draft 0x00556130 ff7 func_00556130 */
void func_00556130(int arg0, int arg1)
{
    func_005560A0();
    func_0055614A(arg0, arg1);
}

/* @draft 0x0055614A ff7 func_0055614A */
void func_0055614A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_00556177);
    func_00430CA2(120, arg1, 64);
}

/* @draft 0x00556177 ff7 func_00556177 */
void func_00556177(int arg0, int arg1)
{
    s16 local_10i[2];
    s16 local_Cd;
    S_00556177_m8 *local_8e;
    int unused_4m;

    local_8e = (S_00556177_m8 *)(func_005BEBC0((int)func_0055623C) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_8e + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8e + 12));
    local_10i[0] = local_8e->f0C - local_8e->f04;
    local_10i[1] = local_8e->f0E - local_8e->f06;
    local_Cd = local_8e->f10 - local_8e->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_10i, (S_005D2B8F_C *)D_00B607B0);
    local_8e->f1C = arg0;
}

/* @draft 0x0055623C ff7 func_0055623C */
void func_0055623C(void)
{
    int unused_30e;
    s16 local_2Ck;
    s16 local_28f;
    S_0055623C_m24 *local_24g;
    int unused_20o;
    s16 local_1Ce;
    s16 local_18p;
    S_0055623C_m14 *local_14a;
    s16 local_10o[2];
    s16 local_Ck;
    int unused_8l[2];

    local_14a = (S_0055623C_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (local_14a->f02 >= 0 && (local_14a->f02 <= 10 && !(local_14a->f02 % 4))) {
        local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_00556953) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f04 = local_14a->f04;
        local_24g->f06 = local_14a->f06;
        local_24g->f08 = local_14a->f08;
    }
    if (!local_14a->f02) {
        local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_00556A8B) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f04 = local_14a->f04;
        local_24g->f06 = local_14a->f06;
        local_24g->f08 = local_14a->f08;
        local_24g->f18 = 0;
    }
    if (local_14a->f02 == 30) {
        local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_00556EBA) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f04 = local_14a->f04;
        local_24g->f06 = local_14a->f06;
        local_24g->f08 = local_14a->f08;
        local_10o[0] = local_14a->f0C - local_24g->f04;
        local_10o[1] = local_14a->f0E - local_24g->f06;
        local_Ck = local_14a->f10 - local_24g->f08;
        local_18p = func_006631F6(local_10o[0] * local_10o[0] + local_10o[1] * local_10o[1] + local_Ck * local_Ck);
        local_24g->f18 = local_18p * 0x1200 / 0xbb8;
        local_24g->f1A = 0;
        local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_00557135) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f04 = local_14a->f04;
        local_24g->f06 = local_14a->f06;
        local_24g->f08 = local_14a->f08;
        local_24g->f18 = local_18p;
        local_24g->f1A = 0;
        local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_005577FB) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f04 = local_14a->f04;
        local_24g->f06 = local_14a->f06;
        local_24g->f08 = local_14a->f08;
        D_00BEC990 = func_005BD3A6(128, 128, 128);
    }
    if (local_14a->f02 == 36) {
        local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_005575CE) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f04 = local_14a->f0C;
        local_24g->f06 = local_14a->f0E;
        local_24g->f08 = local_14a->f10;
        D_00BF7579 = 0;
        D_00BF757A = D_00BF7579;
        D_00BF7578 = 32;
        func_005BFBD5(0x1000, 10);
    }
    if (local_14a->f02 > 50 && local_14a->f02 < 66) {
        for (local_1Ce = 0; local_1Ce < 2; local_1Ce++) {
            local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_00556805) * 32 + (int)&D_00BECDC8[0].f00);
            D_00B607D0 = local_14a->f02 * 512;
            local_2Ck = func_00661FF8(D_00B607D0) * 800 >> 12;
            local_28f = func_00661FBD(D_00B607D0) * 800 >> 12;
            local_24g->f04 = local_14a->f0C + local_2Ck;
            local_24g->f06 = local_14a->f0E + rand() % 800;
            local_24g->f08 = local_14a->f10 + local_28f;
            local_24g->f0C = local_2Ck >> 2;
            local_24g->f10 = local_28f >> 2;
            local_24g->f16 = 0;
        }
    }
    if (local_14a->f02 == 67) {
        local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_00556DA5) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f04 = local_14a->f0C;
        local_24g->f06 = local_14a->f0E;
        local_24g->f08 = local_14a->f10;
    }
    if (local_14a->f02 == 72) {
        func_005C00C8(local_14a->f1C);
        for (local_1Ce = 0; local_1Ce < 4; local_1Ce++) {
            local_24g = (S_0055623C_m24 *)(func_005BEBC0((int)func_00556805) * 32 + (int)&D_00BECDC8[0].f00);
            local_24g->f04 = local_14a->f0C;
            local_24g->f06 = local_14a->f0E;
            local_24g->f08 = local_14a->f10;
            local_24g->f04 += rand() % 0x4b0 - 600;
            local_24g->f06 += rand() % 0x4b0 - 600;
            local_24g->f08 += rand() % 0x4b0 - 600;
            local_24g->f16 = 1;
        }
        func_00430CA2(250, local_14a->f1C, 64);
    }
    local_14a->f02++;
    if (local_14a->f02 == 80) {
        func_005BFBD5(0, 10);
        local_14a->f00 = 0xffff;
    }
}

/* @draft 0x00556805 ff7 func_00556805 */
void func_00556805(void)
{
    int local_Cb;
    int local_8;
    S_00556805_m4 *local_4i;

    local_4i = (S_00556805_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 21;
    local_8 = 22;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f16 ? 0x5000 : 0x4000, 0);
    D_0089DAFC = local_4i->f02;
    D_0089DAF0 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B607E8);
    D_0089DAF4 = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B607E8);
    D_00B607D4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089DAF0, D_00BD27D8 + 112, 12, D_00B607D4);
    if (!D_00DB2454) {
        if (!local_4i->f16) {
            local_4i->f04 += local_4i->f0C;
            local_4i->f08 += local_4i->f10;
            local_4i->f06 -= 100;
        }
        if (D_0089DAF0) {
            local_4i->f02++;
            if (local_4i->f02 >= D_0089DAF0->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00556953 ff7 func_00556953 */
void func_00556953(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_00556953_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00556953_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089DB00 = func_00688905(0, D_00B607E8);
    func_00662598((P_009E5084 *)D_00B607F0, (S_005D2B8F_C *)(int)local_54g);
    D_00B607A0 = 0x4000 - local_24o->f02 * 800;
    D_00B6079C = D_00B607A0;
    D_00B60798 = D_00B6079C;
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)&D_00B60798);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089DB0A = local_24o->f02 * 6;
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB00, D_00BD27D8 + 112, 12, D_00B607D4);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00556A8B ff7 func_00556A8B */
void func_00556A8B(void)
{
    s16 local_5Cm[2];
    s16 local_58h;
    int local_54f[4];
    int local_44d[2];
    int local_3Cf[2];
    int unused_34j[4];
    S_00556A8B_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00556A8B_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_5Cm[0] = 0;
    local_5Cm[1] = 0;
    local_58h = 0;
    func_00662598((P_009E5084 *)(int)local_5Cm, (S_005D2B8F_C *)(int)local_54f);
    D_00B607E0 = local_24o->f18;
    D_00B607DC = D_00B607E0;
    D_00B607D8 = D_00B607DC;
    func_00662E50((S_005D2B8F_C *)(int)local_54f, (P_00A97BB4 *)&D_00B607D8);
    *(int *)((char *)local_44d + 2) = local_24o->f04;
    *(int *)((char *)local_44d + 6) = local_24o->f06;
    *(int *)((char *)local_3Cf + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089DB1A = 0x1000 - D_00B607F8 * 512;
    D_0089DB10 = func_00688905(2, D_00B607E8);
    func_00662E1F(0, 0, 0);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB10, D_00BD27D8 + 112, 12, D_00B607D4);
    local_5Cm[0] = local_24o->f02 * 256;
    local_5Cm[1] = local_24o->f02 * 512;
    local_58h = 0;
    func_00662598((P_009E5084 *)(int)local_5Cm, (S_005D2B8F_C *)(int)local_54f);
    D_00B607E0 = local_24o->f18;
    D_00B607DC = D_00B607E0;
    D_00B607D8 = D_00B607DC;
    func_00662E50((S_005D2B8F_C *)(int)local_54f, (P_00A97BB4 *)&D_00B607D8);
    *(int *)((char *)local_44d + 2) = local_24o->f04;
    *(int *)((char *)local_44d + 6) = local_24o->f06;
    *(int *)((char *)local_3Cf + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089DB10 = func_00688905(3, D_00B607E8);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB10, D_00BD27D8 + 112, 12, D_00B607D4);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), 0x2000, 0);
    D_0089DB2A = D_00B607F8 * 16;
    D_0089DB29 = D_0089DB2A;
    D_0089DB28 = D_0089DB29;
    D_0089DB2C = local_24o->f02 % 2;
    D_00B607D4 = func_005D1F6B((S_005D1F6B_8 *)D_0089DB20, D_00BD27D8 + 112, 12, D_00B607D4);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 <= 8) {
            D_00B607F8++;
        }
        if (local_24o->f02 > 22) {
            D_00B607F8--;
            local_24o->f18 -= 0x514;
        } else {
            local_24o->f18 += 500;
        }
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00556DA5 ff7 func_00556DA5 */
void func_00556DA5(void)
{
    S_00556DA5_m4 *local_4i;

    local_4i = (S_00556DA5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 2) {
            func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
            func_00662E1F(0, 0, 0);
            D_0089DB30 = func_00688905(18, D_00B607E8);
            D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB30, D_00BD27D8 + 112, 12, D_00B607D4);
            D_0089DB30 = func_00688905(19, D_00B607E8);
            D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB30, D_00BD27D8 + 112, 12, D_00B607D4);
        }
        if (local_4i->f02 == 3) {
            D_00BEC990 = func_005BD3A6(128, 128, 128);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x00556EBA ff7 func_00556EBA */
void func_00556EBA(void)
{
    s16 local_58j;
    int local_54h[4];
    int local_44e[2];
    int local_3Cg[2];
    S_00556EBA_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_00556EBA_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089DB60 = func_00688905(9, D_00B607E8);
    local_58j = local_34e->f02 < 6 ? local_34e->f02 : 6;
    func_00662598((P_009E5084 *)D_0089DB70, (S_005D2B8F_C *)(int)local_54h);
    func_00661AF5((S_005D2B8F_C *)D_00B607B0, (S_005D2B8F_C *)(int)local_54h, (S_00663133_8 *)(int)local_54h);
    local_8h = 0x4000 - local_58j * 0x400;
    local_10a = local_8h;
    local_Ci = local_34e->f18 * local_58j / 6;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44e + 2) = local_34e->f04;
    *(int *)((char *)local_44e + 6) = local_34e->f06;
    *(int *)((char *)local_3Cg + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54h, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_0089DB6A = 0x1000 - D_0089DB58 * 128;
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB60, D_00BD27D8 + 112, 12, D_00B607D4);
    func_00662598((P_009E5084 *)D_0089DB70, (S_005D2B8F_C *)(int)local_54h);
    func_00661AF5((S_005D2B8F_C *)D_00B607B0, (S_005D2B8F_C *)(int)local_54h, (S_00663133_8 *)(int)local_54h);
    local_8h = 0x2000 - local_58j * 512;
    local_10a = local_8h;
    local_Ci = local_34e->f18 * local_58j / 6;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44e + 2) = local_34e->f04;
    *(int *)((char *)local_44e + 6) = local_34e->f06;
    *(int *)((char *)local_3Cg + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54h, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB60, D_00BD27D8 + 112, 12, D_00B607D4);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 > 6) {
            D_0089DB58 -= 2;
        }
        local_34e->f02++;
        if (local_34e->f02 == 10) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00557135 ff7 func_00557135 */
void func_00557135(void)
{
    int local_50j;
    s16 local_4Ck;
    int local_48f[4];
    int local_38d[2];
    int local_30c[2];
    S_00557135_m28 *local_28a;
    S_00557135_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00557135_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Ck = local_24o->f02 < 6 ? local_24o->f02 : 6;
    D_00B607A8 = 0;
    D_00B607AA = 0;
    D_00B607AC = local_24o->f18 * local_4Ck / 6;
    D_00B607C2 = local_24o->f04;
    D_00B607C6 = local_24o->f06;
    D_00B607CA = local_24o->f08;
    func_00663133((S_00663133_8 *)D_00B607B0);
    func_006631C7((S_00660E0B_8 *)D_00B607B0);
    func_00662A63((P_009E5084 *)&D_00B607A8, (S_00662A63_C *)&D_00B607A8, (int *)(int)&local_50j);
    func_00662598((P_009E5084 *)D_0089DBB0, (S_005D2B8F_C *)(int)local_48f);
    func_00661AF5((S_005D2B8F_C *)D_00B607B0, (S_005D2B8F_C *)(int)local_48f, (S_00663133_8 *)(int)local_48f);
    func_00662E50((S_005D2B8F_C *)(int)local_48f, (P_00A97BB4 *)D_0089DB80);
    *(int *)((char *)local_38d + 2) = D_00B607A8;
    *(int *)((char *)local_38d + 6) = D_00B607AA;
    *(int *)((char *)local_30c + 2) = D_00B607AC;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089DB9A = 0x1000 - D_0089DB78 * 512;
    func_00662E1F(0, 0, 0);
    D_0089DB90 = func_00688905(4, D_00B607E8);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB90, D_00BD27D8 + 112, 12, D_00B607D4);
    D_0089DB90 = func_00688905(5, D_00B607E8);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB90, D_00BD27D8 + 112, 12, D_00B607D4);
    D_0089DB90 = func_00688905(6, D_00B607E8);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB90, D_00BD27D8 + 112, 12, D_00B607D4);
    func_005D2AB4((P_009E5084 *)&D_00B607A8, 0x3000, 0);
    D_0089DBAA = D_0089DB78 * 20;
    D_0089DBA9 = D_0089DBAA;
    D_0089DBA8 = D_0089DBA9;
    D_0089DBAC = local_24o->f02 % 2;
    D_00B607D4 = func_005D1F6B((S_005D1F6B_8 *)D_0089DBA0, D_00BD27D8 + 112, 12, D_00B607D4);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 5) {
            local_28a = (S_00557135_m28 *)(func_005BEBC0((int)func_0055746E) * 32 + (int)&D_00BECDC8[0].f00);
            local_28a->f04 = D_00B607A8;
            local_28a->f06 = D_00B607AA;
            local_28a->f08 = D_00B607AC;
        }
        if (local_24o->f02 > 6) {
            D_0089DB78 -= 2;
        }
        local_24o->f02++;
        if (local_24o->f02 == 10) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055746E ff7 func_0055746E */
void func_0055746E(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0055746E_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0055746E_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089DB48 = func_00688905(7, D_00B607E8);
    if (local_34e->f02 > 1) {
        func_00662598((P_009E5084 *)D_0089DB40, (S_005D2B8F_C *)(int)local_54j);
        func_00661AF5((S_005D2B8F_C *)D_00B607B0, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
        local_8h = 0x2000 - local_34e->f02 * 800;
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
        D_0089DB52 = local_34e->f02 * 400;
        D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DB48, D_00BD27D8 + 112, 12, D_00B607D4);
    }
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 10) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x005575CE ff7 func_005575CE */
void func_005575CE(void)
{
    int unused_88p;
    s16 local_84i[2];
    s16 local_80g;
    int local_7Ck[4];
    int local_6Ck[2];
    int local_64e[2];
    int local_5Ci;
    int local_58c;
    int local_54c;
    int local_50d;
    int local_4Cd;
    int local_48b;
    int local_44b;
    int local_40p;
    int unused_3Cn[2];
    S_005575CE_m34 *local_34n;
    int local_30n[8];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_34n = (S_005575CE_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_5Ci = 10;
    local_58c = 11;
    local_54c = 12;
    local_50d = 13;
    local_4Cd = 14;
    local_48b = 15;
    local_44b = 16;
    local_40p = 17;
    local_80g = 0;
    local_84i[1] = local_80g;
    local_84i[0] = local_84i[1];
    func_00662598((P_009E5084 *)(int)local_84i, (S_005D2B8F_C *)(int)local_7Ck);
    local_8i = func_00661FF8(local_34n->f02 * 51) * 0x3000 >> 12;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_7Ck, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_6Ck + 2) = local_34n->f04;
    *(int *)((char *)local_6Ck + 6) = local_34n->f06;
    *(int *)((char *)local_64e + 2) = local_34n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_7Ck, (S_00660E0B_8 *)(int)local_30n);
    func_00663133((S_00663133_8 *)(int)local_30n);
    func_006631C7((S_00660E0B_8 *)(int)local_30n);
    func_00662E1F(0, 0, 0);
    D_0089DBB8 = func_00688905(8, D_00B607E8);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DBB8, D_00BD27D8 + 112, 12, D_00B607D4);
    D_0089DBB8 = func_00688905(*(int *)((char *)&local_5Ci + (local_34n->f02 % 8) * 4), D_00B607E8);
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DBB8, D_00BD27D8 + 112, 12, D_00B607D4);
    func_005D2AB4((P_009E5084 *)((int)local_34n + 4), 0x3000, 0);
    D_0089DBD4 = local_34n->f02 % 2;
    D_00B607D4 = func_005D1F6B((S_005D1F6B_8 *)D_0089DBC8, D_00BD27D8 + 112, 12, D_00B607D4);
    if (D_00DB2454) {
    } else {
        local_34n->f02++;
        if (local_34n->f02 == 40) {
            local_34n->f00 = 0xffff;
        }
    }
}

/* @draft 0x005577FB ff7 func_005577FB */
void func_005577FB(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_005577FB_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_005577FB_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089DBE0 = func_00688905(1, D_00B607E8);
    func_00662598((P_009E5084 *)D_0089DBD8, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B607B0, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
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
    D_0089DBEA = local_34e->f02 * 256;
    D_00B607D4 = func_005D1B14((S_005D1B14_8 *)&D_0089DBE0, D_00BD27D8 + 112, 12, D_00B607D4);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}
