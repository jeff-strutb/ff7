#include "game.h"

/* @draft 0x00557950 ff7 func_00557950 */
void func_00557950(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B60804) {
        local_E4o = 13;
        local_4i = (S_00428FFC_mC *)D_0089DD38;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/yuwaku", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B60804, local_18e);
    }
}

/* @draft 0x005579E0 ff7 func_005579E0 */
void func_005579E0(int arg0, int arg1)
{
    func_00557950();
    func_005579FA(arg0, arg1);
}

/* @draft 0x005579FA ff7 func_005579FA */
void func_005579FA(int arg0, int arg1)
{
    func_005BEBC0((int)func_00557A58);
    func_005BFCAE(arg0, arg1, 4, (int)func_00557AA4);
    func_00430CA2(125, arg1, 64);
    D_00BF7578 = 64;
    D_00BF7579 = 32;
    D_00BF757A = 96;
    func_005BFBD5(0x1000, 10);
}

/* @draft 0x00557A58 ff7 func_00557A58 */
void func_00557A58(void)
{
    S_00557A58_m4 *local_4i;

    local_4i = (S_00557A58_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f02 ^= 1;
    if (D_00BF756C <= 1) {
        func_005BFBD5(0, 10);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00557AA4 ff7 func_00557AA4 */
void func_00557AA4(int arg0, int arg1)
{
    S_00557AA4_m4 *local_4i;

    local_4i = (S_00557AA4_m4 *)(func_005BEBC0((int)func_00557B1A) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x00557B1A ff7 func_00557B1A */
void func_00557B1A(void)
{
    s16 local_54j[2];
    s16 local_50g;
    int unused_4Cd;
    int local_48f[8];
    S_00557B1A_m28 *local_28e;
    int unused_24n;
    s16 local_20p;
    s16 local_1Cd[2];
    s16 local_18o;
    S_00557B1A_m14 *local_14;
    int unused_10g[4];

    local_14 = (S_00557B1A_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14->f02) {
            local_28e = (S_00557B1A_m28 *)(func_005BEBC0((int)func_00557F35) * 32 + (int)&D_00BECDC8[0].f00);
            local_28e->f04 = local_14->f04;
            local_28e->f06 = local_14->f06;
            local_28e->f08 = local_14->f08;
            local_28e->f1A = 0;
            local_28e->f16 = 0;
            local_28e->f18 = 0x1000;
            local_28e->f14 = func_00662033(local_14->f0C - local_14->f04, local_14->f10 - local_14->f08);
            local_28e->f06 = 0xf9c0;
            local_28e->f0C = (local_14->f0C - local_14->f04) / 20;
            local_28e->f0E = 0;
            local_28e->f10 = (local_14->f10 - local_14->f08) / 20;
        }
        if (local_14->f02 == 40) {
            for (local_20p = 0; local_20p < 16; local_20p++) {
                local_28e = (S_00557B1A_m28 *)(func_005BEBC0((int)func_00557DC8) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_14->f1C, D_00BD2828[local_14->f1C].f2B, (P_00BADF18 *)((int)local_28e + 4));
                local_1Cd[0] = 0;
                local_1Cd[1] = 0;
                local_18o = 80;
                local_54j[0] = local_20p * 256;
                local_54j[1] = rand();
                local_50g = 0;
                func_00662598((P_009E5084 *)(int)local_54j, (S_005D2B8F_C *)(int)local_48f);
                func_006617FF((S_005D2B8F_C *)(int)local_48f, (P_009E5084 *)(int)local_1Cd, (P_00BADF18 *)((int)local_28e + 12));
                local_28e->f04 += local_28e->f0C * 4;
                local_28e->f06 += local_28e->f0E * 4;
                local_28e->f08 += local_28e->f10 * 4;
            }
            func_005C00C8(local_14->f1C);
        }
        if (local_14->f02 < 8) {
            D_00B60808 += 6;
        }
        if (local_14->f02 > 52) {
            D_00B60808 -= 6;
        }
        local_14->f02++;
        if (local_14->f02 == 60) {
            local_14->f00 = 0xffff;
        }
    }
}

/* @draft 0x00557DC8 ff7 func_00557DC8 */
void func_00557DC8(void)
{
    S_00557DC8_m4 *local_4i;

    local_4i = (S_00557DC8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_0089DE4C = local_4i->f02;
    D_0089DE44 = func_00688945(12, D_00B60804);
    D_0089DE40 = func_00688985(12, D_00B60804);
    D_00B607FC = func_005D1F6B((S_005D1F6B_8 *)&D_0089DE40, D_00BD27D8 + 112, 12, D_00B607FC);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0C -= local_4i->f0C / 8;
        local_4i->f0E -= local_4i->f0E / 8;
        local_4i->f10 -= local_4i->f10 / 8;
        local_4i->f02++;
        if (local_4i->f02 == D_0089DE40->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00557F35 ff7 func_00557F35 */
void func_00557F35(void)
{
    s16 local_78i[2];
    s16 local_74g;
    int local_70h[4];
    int local_60e[2];
    int local_58f[2];
    S_00557F35_m50 *local_50c;
    s16 local_4Cg;
    int unused_48m[3];
    S_00557F35_m3C *local_3Cf;
    int unused_38k;
    int local_34a[9];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cf = (S_00557F35_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = local_3Cf->f18 * 18 >> 3;
    local_Cj = local_8h;
    local_10n = local_Cj;
    local_78i[0] = 0xfc00;
    local_78i[1] = local_3Cf->f16;
    local_74g = 0;
    func_00662598((P_009E5084 *)(int)local_78i, (S_005D2B8F_C *)(int)local_70h);
    func_00662E50((S_005D2B8F_C *)(int)local_70h, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_60e + 2) = local_3Cf->f04 + (func_00661FF8((local_3Cf->f1A << 12) / 20) >> 2);
    *(int *)((char *)local_60e + 6) = local_3Cf->f06;
    *(int *)((char *)local_58f + 2) = local_3Cf->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70h, (S_00660E0B_8 *)(int)local_34a);
    func_00663133((S_00663133_8 *)(int)local_34a);
    func_006631C7((S_00660E0B_8 *)(int)local_34a);
    func_00662E1F(0, 0, 0);
    D_0089DE94 = 136;
    D_0089DE90 = func_00688905(0, D_00B60804);
    D_00B607FC = func_005D1B14((S_005D1B14_8 *)&D_0089DE90, D_00BD27D8 + 112, 12, D_00B607FC);
    local_8h = local_3Cf->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662598((P_009E5084 *)(int)local_78i, (S_005D2B8F_C *)(int)local_70h);
    func_00662E50((S_005D2B8F_C *)(int)local_70h, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_60e + 2) = local_3Cf->f04 + (func_00661FF8((local_3Cf->f1A << 12) / 20) >> 2);
    *(int *)((char *)local_60e + 6) = local_3Cf->f06;
    *(int *)((char *)local_58f + 2) = local_3Cf->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70h, (S_00660E0B_8 *)(int)local_34a);
    func_00663133((S_00663133_8 *)(int)local_34a);
    func_006631C7((S_00660E0B_8 *)(int)local_34a);
    D_0089DE94 = 128;
    D_0089DE90 = func_00688905(D_0089DEA0[local_3Cf->f02 % 7], D_00B60804);
    D_00B607FC = func_005D1B14((S_005D1B14_8 *)&D_0089DE90, D_00BD27D8 + 112, 12, D_00B607FC);
    if (D_00DB2454) {
    } else {
        if (local_3Cf->f02 < 20) {
            local_3Cf->f16 += 128;
            local_3Cf->f1A++;
            local_3Cf->f04 += local_3Cf->f0C;
            local_3Cf->f08 += local_3Cf->f10;
            for (local_4Cg = 0; local_4Cg < 2; local_4Cg++) {
                local_50c = (S_00557F35_m50 *)(func_005BEBC0((int)func_005583FF) * 32 + (int)&D_00BECDC8[0].f00);
                local_50c->f04 = local_3Cf->f04 + rand() % 400 + (-200);
                local_50c->f06 = local_3Cf->f06 + rand() % 400 + (-200);
                local_50c->f08 = local_3Cf->f08 + rand() % 400 + (-200);
                local_50c->f16 = rand() % 4;
                local_50c->f1A = rand();
            }
        }
        if (local_3Cf->f02 >= 20) {
            local_3Cf->f16 += 512;
            local_3Cf->f06 += 40;
            local_3Cf->f18 -= 200;
            for (local_4Cg = 0; local_4Cg < 2; local_4Cg++) {
                local_50c = (S_00557F35_m50 *)(func_005BEBC0((int)func_0055852D) * 32 + (int)&D_00BECDC8[0].f00);
                D_00B60800 = rand() % 0x1000;
                local_50c->f04 = local_3Cf->f04 + (func_00661FF8(D_00B60800) * local_3Cf->f18 / 12 >> 12);
                local_50c->f08 = local_3Cf->f08 + (func_00661FBD(D_00B60800) * local_3Cf->f18 / 12 >> 12);
                local_50c->f06 = local_3Cf->f06 + rand() % 200 + (-100);
                local_50c->f16 = rand() % 4;
            }
        }
        local_3Cf->f02++;
        if (local_3Cf->f02 == 40) {
            local_3Cf->f00 = 0xffff;
        }
    }
}

/* @draft 0x005583FF ff7 func_005583FF */
void func_005583FF(void)
{
    int unused_8d;
    S_005583FF_m4 *local_4i;

    local_4i = (S_005583FF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089DE54 = func_00688945(D_0089DE60[local_4i->f16], D_00B60804);
    D_0089DE50 = func_00688985(D_0089DE60[local_4i->f16], D_00B60804);
    D_0089DE5C = local_4i->f02 % D_0089DE50->f00->f04;
    D_00B607FC = func_005D1F6B((S_005D1F6B_8 *)&D_0089DE50, D_00BD27D8 + 112, 12, D_00B607FC);
    if (!D_00DB2454) {
        local_4i->f1A++;
        local_4i->f06 += func_00661FF8(local_4i->f1A * 512) * 50 >> 12;
        local_4i->f02++;
        if (local_4i->f02 == D_0089DE50->f00->f04 * 2) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055852D ff7 func_0055852D */
void func_0055852D(void)
{
    S_0055852D_m4 *local_4i;

    local_4i = (S_0055852D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089DE7C = local_4i->f02;
    D_0089DE74 = func_00688945(D_0089DE80[local_4i->f16], D_00B60804);
    D_0089DE70 = func_00688985(D_0089DE80[local_4i->f16], D_00B60804);
    D_00B607FC = func_005D1F6B((S_005D1F6B_8 *)&D_0089DE70, D_00BD27D8 + 112, 12, D_00B607FC);
    if (!D_00DB2454) {
        local_4i->f06 += 180;
        local_4i->f02++;
        if (local_4i->f02 == D_0089DE70->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
