#include "game.h"

/* @draft 0x00545FA0 ff7 func_00545FA0 */
void func_00545FA0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    D_00B5EA78 = 0;
    D_00B5EA70 = 16;
    if (D_0099F688 && !D_00B5EA7C) {
        local_E4o = 26;
        local_4i = (S_00428FFC_mC *)D_0089A9F8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KUEISA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5EA7C, local_18e);
    }
}

/* @draft 0x00546042 ff7 func_00546042 */
void func_00546042(int arg0, int arg1)
{
    func_00546057(arg0, arg1);
}

/* @draft 0x00546057 ff7 func_00546057 */
void func_00546057(int arg0, int arg1)
{
    int local_4i;

    func_00545FA0();
    D_00B5EA38 = arg0;
    local_4i = func_005BEBC0((int)func_005460D3) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00B5EA28);
    func_00430CA2(305, arg1, 0);
}

/* @draft 0x005460D3 ff7 func_005460D3 */
void func_005460D3(void)
{
    int unused_50c[13];
    S_005460D3_m1C *local_1Ci;
    int unused_18p;
    s16 local_14c;
    int unused_10k;
    S_005460D3_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_005460D3_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!local_Cj->f02) {
        local_1Ci = (S_005460D3_m1C *)(func_005BEBC0((int)func_00546208) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ci->f04 = local_Cj->f04;
        local_1Ci->f06 = local_Cj->f06;
        local_1Ci->f08 = local_Cj->f08;
        D_00BF757C = 0x1000;
    }
    if (local_Cj->f02 == 13) {
        func_005BFAB7(2);
    }
    if (local_Cj->f02 == 15) {
        func_005BFBAC(15);
    }
    if (local_Cj->f02 == 70) {
        for (local_14c = 0; local_14c < 10; local_14c++) {
            if (D_00B5EA38 & 1 << local_14c) {
                func_005C00C8(local_14c);
            }
        }
    }
    local_Cj->f02++;
    if (local_Cj->f02 == 80) {
        func_005BFBD5(0, 20);
        local_Cj->f00 = 0xffff;
    }
}

/* @draft 0x00546208 ff7 func_00546208 */
void func_00546208(void)
{
    S_00546208_m14 *local_14i;
    s16 local_10d;
    s16 local_Cf[2];
    s16 local_8f;
    S_00546208_m4 *local_4i;

    local_4i = (S_00546208_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089AD08 = func_00688985(20, D_00B5EA7C);
    D_0089AD0C = func_00688945(20, D_00B5EA7C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), (func_00661FF8(local_4i->f02 * 768) * 0x800 >> 12) + 0x3000, 0);
    D_0089AD14 = D_00B5EA80;
    D_0089AD12 = D_00B5EA70 * 8;
    D_0089AD11 = D_0089AD12;
    D_0089AD10 = D_0089AD11;
    D_00B5EA34 = func_005D1F6B((S_005D1F6B_8 *)&D_0089AD08, D_00BD27D8 + 112, 12, D_00B5EA34);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 15) {
            local_4i->f06 -= 100;
        }
        if (local_4i->f02 == 15) {
            D_00B5EA80++;
            local_14i = (S_00546208_m14 *)(func_005BEBC0((int)func_005472C8) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f04 = local_4i->f04;
            local_14i->f06 = local_4i->f06;
            local_14i->f08 = local_4i->f08;
            local_14i->f18 = 0x800;
            local_14i = (S_00546208_m14 *)(func_005BEBC0((int)func_005467B6) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f04 = local_4i->f04;
            local_14i->f06 = local_4i->f06;
            local_14i->f08 = local_4i->f08;
            local_Cf[0] = D_00B5EA28 - local_4i->f04;
            local_Cf[1] = D_00B5EA2A - local_4i->f06;
            local_8f = D_00B5EA2C - local_4i->f08;
            func_005D2B8F((P_00A76A1C *)(int)local_Cf, (S_005D2B8F_C *)D_00B5EA08);
            D_00B5EA74 = func_006631F6(local_Cf[0] * local_Cf[0] + local_Cf[1] * local_Cf[1] + local_8f * local_8f);
            for (local_10d = 0; local_10d < 10; local_10d++) {
                local_14i = (S_00546208_m14 *)(func_005BEBC0((int)func_0054657E) * 32 + (int)&D_00BECDC8[0].f00);
                local_14i->f04 = local_4i->f04;
                local_14i->f06 = local_4i->f06;
                local_14i->f08 = local_4i->f08;
                local_14i->f18 = (D_00B5EA74 << 12) / 0x7d0;
                local_14i->f0C = rand() % 0x400 - 512;
                local_14i->f0E = rand() % 0x400 + 512;
                local_14i->f10 = 0x400;
                local_14i->f14 = rand() % 8;
                local_14i->f16 = local_10d % 2;
            }
        }
        if (local_4i->f02 > 15) {
            D_00B5EA70--;
        }
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054657E ff7 func_0054657E */
void func_0054657E(void)
{
    int unused_7Cb[12];
    int local_4Ck[4];
    int local_3C[2];
    int local_34e[2];
    s16 local_2Cf;
    s16 local_28a;
    S_0054657E_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0054657E_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2Cf = local_24o->f02 < 47 ? 8 : 55 - local_24o->f02;
    func_0066239E((P_00B3F1F0 *)((int)local_24o + 12), (S_00663133_8 *)(int)local_4Ck);
    func_00661AF5((S_005D2B8F_C *)D_00B5EA08, (S_005D2B8F_C *)(int)local_4Ck, (S_00663133_8 *)(int)local_4Ck);
    D_0089AC24 = local_24o->f18;
    D_0089AC28 = 0x2000;
    D_0089AC20 = D_0089AC28;
    func_00662E50((S_005D2B8F_C *)(int)local_4Ck, (P_00A97BB4 *)&D_0089AC20);
    *(int *)((char *)local_3C + 2) = local_24o->f04;
    *(int *)((char *)local_3C + 6) = local_24o->f06;
    *(int *)((char *)local_34e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Ck, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    if (!local_24o->f16) {
        D_0089AC10 = func_00688985(23, D_00B5EA7C);
        D_0089AC14 = func_00688945(23, D_00B5EA7C);
    } else {
        D_0089AC10 = func_00688985(24, D_00B5EA7C);
        D_0089AC14 = func_00688945(24, D_00B5EA7C);
    }
    D_0089AC1C = *(s16 *)((char *)D_0089AC70[local_24o->f16] + local_24o->f14 * 2);
    D_0089AC1A = local_2Cf * 16;
    D_0089AC19 = D_0089AC1A;
    D_0089AC18 = D_0089AC19;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089AC10, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_28a = local_24o->f16 ? 12 : 20;
        local_24o->f14++;
        if (local_24o->f14 == local_28a) {
            local_24o->f14 -= 4;
        }
        local_24o->f02++;
        if (local_24o->f02 == 55) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x005467B6 ff7 func_005467B6 */
void func_005467B6(void)
{
    int local_64j;
    s16 local_60g[2];
    s16 local_5Ck;
    int local_58e[4];
    int local_48c[2];
    int local_40e[2];
    S_005467B6_m38 *local_38a;
    int unused_34l;
    s16 local_30a[2];
    s16 local_2Ca;
    int unused_28h;
    S_005467B6_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_005467B6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_5Ck = 0;
    local_60g[1] = local_5Ck;
    local_60g[0] = local_60g[1];
    func_00662598((P_009E5084 *)(int)local_60g, (S_005D2B8F_C *)(int)local_58e);
    D_00B5EA68 = 0x1000;
    D_00B5EA64 = D_00B5EA68;
    D_00B5EA60 = D_00B5EA64;
    func_00662E50((S_005D2B8F_C *)(int)local_58e, (P_00A97BB4 *)&D_00B5EA60);
    *(int *)((char *)local_48c + 2) = local_24l->f04;
    *(int *)((char *)local_48c + 6) = local_24l->f06;
    *(int *)((char *)local_40e + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089ACC4 = 8;
    D_0089ACCA = D_00B5EA78 * 16;
    D_0089ACC0 = func_00688905(D_0089ACD0[local_24l->f02 % 10], D_00B5EA7C);
    D_00B5EA34 = func_005D1B14((S_005D1B14_8 *)&D_0089ACC0, D_00BD27D8 + 112, 12, D_00B5EA34);
    local_60g[0] = 0;
    local_60g[1] = local_24l->f02 * 512;
    local_5Ck = local_24l->f02 * 256;
    func_00662598((P_009E5084 *)(int)local_60g, (S_005D2B8F_C *)(int)local_58e);
    D_00B5EA68 = 0x1000;
    D_00B5EA64 = D_00B5EA68;
    D_00B5EA60 = D_00B5EA64;
    func_00662E50((S_005D2B8F_C *)(int)local_58e, (P_00A97BB4 *)&D_00B5EA60);
    *(int *)((char *)local_48c + 2) = local_24l->f04;
    *(int *)((char *)local_48c + 6) = local_24l->f06;
    *(int *)((char *)local_40e + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089ACC0 = func_00688905(11, D_00B5EA7C);
    D_0089ACCA = (rand() % 64 + 64) * D_00B5EA78 / 8;
    D_00B5EA34 = func_005D1B14((S_005D1B14_8 *)&D_0089ACC0, D_00BD27D8 + 112, 12, D_00B5EA34);
    local_60g[0] = 0;
    local_60g[1] = local_24l->f02 * 64;
    local_5Ck = local_24l->f02 * 64;
    func_00662598((P_009E5084 *)(int)local_60g, (S_005D2B8F_C *)(int)local_58e);
    D_00B5EA68 = 0x1000;
    D_00B5EA64 = D_00B5EA68;
    D_00B5EA60 = D_00B5EA64;
    func_00662E50((S_005D2B8F_C *)(int)local_58e, (P_00A97BB4 *)&D_00B5EA60);
    *(int *)((char *)local_48c + 2) = local_24l->f04;
    *(int *)((char *)local_48c + 6) = local_24l->f06;
    *(int *)((char *)local_40e + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_0089ACCA = 0x1000 - D_00B5EA78 * 512;
    D_0089ACC4 = 128;
    D_0089ACC0 = func_00688905(0, D_00B5EA7C);
    D_00B5EA34 = func_005D1B14((S_005D1B14_8 *)&D_0089ACC0, D_00BD27D8 + 112, 12, D_00B5EA34);
    if (D_00DB2454) {
    } else {
        if (local_24l->f02 < 8) {
            D_00B5EA78++;
        }
        if (local_24l->f02 > 42) {
            D_00B5EA78--;
        }
        if (!(local_24l->f02 % 2)) {
            local_38a = (S_005467B6_m38 *)(func_005BEBC0((int)func_00546DF6) * 32 + (int)&D_00BECDC8[0].f00);
            local_38a->f04 = local_24l->f04;
            local_38a->f06 = local_24l->f06;
            local_38a->f08 = local_24l->f08;
            local_38a->f18 = rand() % 0x800 + 0x800;
            local_60g[0] = rand() % 0x400 - 512;
            local_60g[1] = rand() % 0x400 - 512;
            local_5Ck = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_60g, (S_00663133_8 *)(int)local_58e);
            func_006619F6((S_00663133_8 *)(int)local_58e, (S_005D2B8F_C *)D_00B5EA08);
            *(int *)((char *)local_40e + 2) = 0;
            *(int *)((char *)local_48c + 6) = *(int *)((char *)local_40e + 2);
            *(int *)((char *)local_48c + 2) = *(int *)((char *)local_48c + 6);
            func_00663133((S_00663133_8 *)(int)local_58e);
            func_006631C7((S_00660E0B_8 *)(int)local_58e);
            local_30a[0] = 0;
            local_30a[1] = 0;
            local_2Ca = D_00B5EA74 / 15;
            func_00662A63((P_009E5084 *)(int)local_30a, (S_00662A63_C *)((int)local_38a + 12), (int *)(int)&local_64j);
        }
        if (!(local_24l->f02 % 3)) {
            local_38a = (S_005467B6_m38 *)(func_005BEBC0((int)func_00546F40) * 32 + (int)&D_00BECDC8[0].f00);
            local_38a->f04 = local_24l->f04;
            local_38a->f06 = local_24l->f06;
            local_38a->f08 = local_24l->f08;
            local_38a->f16 = rand() % 6;
            local_38a->f18 = 0x800;
            local_60g[0] = rand() % 512 - 256;
            local_60g[1] = rand() % 512 - 256;
            local_5Ck = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_60g, (S_00663133_8 *)(int)local_58e);
            func_006619F6((S_00663133_8 *)(int)local_58e, (S_005D2B8F_C *)D_00B5EA08);
            *(int *)((char *)local_40e + 2) = 0;
            *(int *)((char *)local_48c + 6) = *(int *)((char *)local_40e + 2);
            *(int *)((char *)local_48c + 2) = *(int *)((char *)local_48c + 6);
            func_00663133((S_00663133_8 *)(int)local_58e);
            func_006631C7((S_00660E0B_8 *)(int)local_58e);
            local_30a[0] = 0;
            local_30a[1] = 0;
            local_2Ca = D_00B5EA74 / 15;
            func_00662A63((P_009E5084 *)(int)local_30a, (S_00662A63_C *)((int)local_38a + 12), (int *)(int)&local_64j);
        }
        local_24l->f02++;
        if (local_24l->f02 == 50) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x00546DF6 ff7 func_00546DF6 */
void func_00546DF6(void)
{
    s16 local_8a;
    S_00546DF6_m4 *local_4i;

    local_4i = (S_00546DF6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089AC78 = func_00688985(22, D_00B5EA7C);
    D_0089AC7C = func_00688945(22, D_00B5EA7C);
    local_8a = local_4i->f02 < 7 ? 8 : 15 - local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    D_0089AC82 = local_8a * 16;
    D_0089AC81 = D_0089AC82;
    D_0089AC80 = D_0089AC81;
    D_00B5EA34 = func_005D1F6B((S_005D1F6B_8 *)&D_0089AC78, D_00BD27D8 + 112, 12, D_00B5EA34);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00546F40 ff7 func_00546F40 */
void func_00546F40(void)
{
    int unused_58d;
    s16 local_54h[2];
    s16 local_50e;
    s16 local_4Cf;
    int local_48d[4];
    int local_38b[2];
    int local_30a[2];
    S_00546F40_m28 *local_28n;
    S_00546F40_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_00546F40_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cf = 0;
    local_4Cf = local_24l->f02 < 12 ? 8 : 20 - local_24l->f02;
    local_54h[0] = 0;
    local_54h[1] = local_24l->f02 * 512;
    local_50e = local_24l->f02 * 256;
    func_00662598((P_009E5084 *)(int)local_54h, (S_005D2B8F_C *)(int)local_48d);
    D_00B5EA58 = local_24l->f18;
    D_00B5EA54 = D_00B5EA58;
    D_00B5EA50 = D_00B5EA54;
    func_00662E50((S_005D2B8F_C *)(int)local_48d, (P_00A97BB4 *)&D_00B5EA50);
    *(int *)((char *)local_38b + 2) = local_24l->f04;
    *(int *)((char *)local_38b + 6) = local_24l->f06;
    *(int *)((char *)local_30a + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089AC98 = func_00688905(D_0089ACA8[local_24l->f16], D_00B5EA7C);
    D_0089ACA2 = local_4Cf * 16;
    D_00B5EA34 = func_005D1B14((S_005D1B14_8 *)&D_0089AC98, D_00BD27D8 + 112, 12, D_00B5EA34);
    if (D_00DB2454) {
    } else {
        local_24l->f04 += local_24l->f0C;
        local_24l->f06 += local_24l->f0E;
        local_24l->f08 += local_24l->f10;
        local_24l->f18 += 128;
        if (local_24l->f06 > -100) {
            local_28n = (S_00546F40_m28 *)(func_005BEBC0((int)func_00547174) * 32 + (int)&D_00BECDC8[0].f00);
            local_28n->f04 = local_24l->f04;
            local_28n->f06 = 0;
            local_28n->f08 = local_24l->f08;
            local_24l->f00 = 0xffff;
        }
        local_24l->f02++;
        if (local_24l->f02 == 20) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x00547174 ff7 func_00547174 */
void func_00547174(void)
{
    int unused_50d;
    s16 local_4Ck[2];
    s16 local_48f;
    int local_44d[4];
    int local_34c[2];
    int local_2Cd[2];
    S_00547174_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00547174_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089AC88 = func_00688905(18, D_00B5EA7C);
    local_4Ck[0] = 0;
    local_4Ck[1] = local_24o->f02 * 256;
    local_48f = 0;
    func_00662598((P_009E5084 *)(int)local_4Ck, (S_005D2B8F_C *)(int)local_44d);
    D_00B5EA48 = local_24o->f02 * 256 + 0x1000;
    D_00B5EA44 = D_00B5EA48;
    D_00B5EA40 = D_00B5EA44;
    func_00662E50((S_005D2B8F_C *)(int)local_44d, (P_00A97BB4 *)&D_00B5EA40);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089AC92 = 128 - local_24o->f02 * 6;
    D_00B5EA34 = func_005D1B14((S_005D1B14_8 *)&D_0089AC88, D_00BD27D8 + 112, 12, D_00B5EA34);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x005472C8 ff7 func_005472C8 */
void func_005472C8(void)
{
    S_005472C8_m4 *local_4i;

    local_4i = (S_005472C8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089ACF8 = func_00688985(21, D_00B5EA7C);
    D_0089ACFC = func_00688945(21, D_00B5EA7C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    D_0089AD02 = D_00B5EA70 * 8;
    D_0089AD01 = D_0089AD02;
    D_0089AD00 = D_0089AD01;
    D_00B5EA34 = func_005D1F6B((S_005D1F6B_8 *)&D_0089ACF8, D_00BD27D8 + 112, 12, D_00B5EA34);
    if (D_00DB2454) {
    } else {
        local_4i->f18 += 0x800;
        D_00B5EA70--;
        local_4i->f02++;
        if (local_4i->f02 == 16) {
            local_4i->f00 = 0xffff;
        }
    }
}
